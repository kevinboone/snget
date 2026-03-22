/*============================================================================

  snget 

  gemini.c

  Handler for Gemini requests

  Copyright (c)2025 Kevin Boone, GPLv3.0

============================================================================*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <signal.h>
#include <errno.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <getopt.h>
#include <openssl/ssl.h>
#include "config.h" 
#include "defs.h" 
#include "mylog.h" 
#include "myerror.h" 
#include "gemini.h" 
#include "fetcher.h" 

/*============================================================================

  gemini_get

============================================================================*/
MyError gemini_get (const char *scheme, const char *host, int port, 
     const char *path, char **_buff, int *length, 
     char _mime[CONFIG_MAX_MIME], int redirs)
  {
  if (port == 0) port = 1965;
  mylog_debug ("gemini_get() host=%s port=%d path=%s", host, port, path);

  SSL_library_init();
  SSL_load_error_strings();
  OPENSSL_config (NULL);

  char hostport[1024];
  snprintf (hostport, sizeof (hostport) - 1, "%s:%d", host, port);
  *_buff = 0;
  char full_uri [CONFIG_MAX_SCHEME + CONFIG_MAX_HOSTNAME + CONFIG_MAX_PATH + 50];
  snprintf (full_uri, sizeof (full_uri) - 1, "%s://%s:%d%s", scheme, host, port, path);

  int ret = -1;
  char *buff = 0;

  const SSL_METHOD* method = SSLv23_method();
  if (method)
    {
    SSL_CTX *ctx = SSL_CTX_new(method);
    if (ctx)
      {
      SSL_CTX_set_timeout (ctx, 1);
      BIO *bio = BIO_new_ssl_connect (ctx);
      if (bio)
        {
        BIO_set_ssl_renegotiate_timeout (bio, 1);
        if (BIO_set_conn_hostname (bio, hostport))
	  {
	  SSL *ssl = NULL;
	  BIO_get_ssl (bio, &ssl);
	  if (ssl)
	    {
	    const char PREFERRED_CIPHERS[] = "HIGH:!aNULL:!kRSA:!PSK:!SRP:!MD5:!RC4";
	    SSL_set_cipher_list (ssl, PREFERRED_CIPHERS);
	    if (SSL_set_tlsext_host_name (ssl, host) == 1)
	      {
	      mylog_debug ("About to do connect");
	      if (BIO_do_connect (bio) == 1)
	        {
	        mylog_debug ("About to do handshake");
	        if (BIO_do_handshake (bio))
 		  {
 		  X509* cert = SSL_get_peer_certificate (ssl);
 		  if(cert) 
 		    { 
 		    X509_free (cert); 
 		    BIO_puts (bio, full_uri);
 		    BIO_puts (bio, "\r\n");
		    int total_len = 0;
		    int len = 0;
                    buff = malloc (0);
		    do
		      {
		      char b[1536] = {};
		      len = BIO_read (bio, b, sizeof(b));
		      //if (len > 0)
		      //   BIO_write (out, buff, len);

                      if (len > 0)
                        {
                        int old_len = total_len;
                        total_len += len;
                        *length = total_len;
                        buff = realloc (buff, total_len + 10); // Leave room
                        memcpy (buff + old_len, b, len);
                        }

		      } while (len > 0 || BIO_should_retry (bio));

                    // We've got some data in the buffer. Look at the first line,
                    //   with the response code

                    char *p = strstr (buff, "\r\n");
                    if (p)
                      {
                      *p = 0;
                      mylog_debug ("Response header is '%s'", buff);
                      char *data_start = p + 2; // skip CRLF

                      int data_offset = data_start - buff;                       
                      mylog_debug ("Data offset is %d", data_offset);
                      char *space = strchr (buff, ' ');
                      if (space) *space = 0;
                      int resp = atoi (buff);
                      mylog_debug ("Received response code %d", resp);
                      int data_len = total_len - data_offset;
                      mylog_debug ("Data len is %d", data_len);
                      if (resp >= 10 && resp < 30)
                        {
                        // Input expected or OK
                        // Let's allocate a little bit more, so the caller can add
                        //   a terminating 0 if necessary
                        *_buff = malloc (data_len + 16);
                        *length = data_len;
                        memcpy (*_buff, data_start, data_len);
                        char *mime = space + 1;
                        strncpy (_mime, mime, CONFIG_MAX_MIME - 1);
                        free (buff);
                        ret = 0;
                        }
                      else if (resp >= 30 && resp < 40)
                        {
                        // Redirection
                        char *redir = space + 1;
                        char _redir [CONFIG_MAX_URL];
                        strncpy (_redir, redir, CONFIG_MAX_URL - 1);
                        mylog_debug ("Redirect to '%s'", redir);
                        redirs++;
                        if (redirs < CONFIG_MAX_REDIRS)
                          {
                          ret = fetcher_get (redir, _buff, length, _mime); 
                          }
                        else
                          {
                          mylog_warn ("Too many redirections");
                          ret = MYERROR_TOO_MANY_REDIRS; 
                          }
                        free (buff);
                        }
                      else if (resp == 51 || resp == 52)
                        {
                        // Not found
			free (buff);
			ret = MYERROR_NOT_FOUND;
			mylog_warn ("Received a 'not found' response");
                        }
                      else
                        {
                        // Anything else is an error 
			free (buff);
			ret = MYERROR_BAD_RESPONSE;
			mylog_warn ("Got a general error response");
                        }
                      }
                    else
                      {
                      free (buff);
                      ret = MYERROR_BAD_RESPONSE;
	              mylog_warn ("No status line in server response");
                      }
		    } 
		  else
                    {
	            mylog_warn ("Server did not provide a certificate");
                    ret = MYERROR_HANDSHAKE;
                    }
	  	  }
	        else
                  {
	          mylog_warn ("BIO_do_handshake() failed");
                  ret = MYERROR_HANDSHAKE;
                  }
	        }
	     else
                {
	        mylog_warn ("BIO_do_connect() failed");
                ret = MYERROR_CONNECT;
                }
	      }
	    }
	  else
            {
	    mylog_warn ("BIO_get_ssl() failed");
            ret = MYERROR_INIT_SSL;
            }
	  }
       else
          {
          mylog_warn ("BIO_set_conn_hostname() failed for '%s'", host);
          ret = MYERROR_INIT_SSL;
          }
        BIO_free_all (bio);
        }
      else
        {
        mylog_warn ("BIO_new_ssl_connect() failed");
        ret = MYERROR_INIT_SSL;
        }

      SSL_CTX_free(ctx);
      }
    else 
      {
      mylog_debug ("SSL_CTX_new() failed");
      ret = MYERROR_INIT_SSL;
      }
    }
  else
    {
    mylog_debug ("SSLv23_method() failed");
    ret = MYERROR_INIT_SSL;
    }

  return ret;
  }

