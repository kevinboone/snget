/*============================================================================

  snget 

  spartan.c

  Handler for Spartan requests

  Copyright (c)2026 Kevin Boone, GPLv3.0

============================================================================*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <getopt.h>
#include "config.h" 
#include "defs.h" 
#include "mylog.h" 
#include "myerror.h" 
#include "spartan.h" 
#include "fetcher.h" 

/*============================================================================

  spartan_get

============================================================================*/
MyError spartan_get (const char *scheme, const char *host, int port, 
     const char *path, char **_buff, int *length, 
     char _mime[CONFIG_MAX_MIME], int redirs)
  {
  if (port == 0) port = 300;
  mylog_debug ("spartan_get() host=%s port=%d path=%s", host, port, path);

  *_buff = 0;
  char full_uri [CONFIG_MAX_SCHEME + CONFIG_MAX_HOSTNAME + CONFIG_MAX_PATH + 50];
  snprintf (full_uri, sizeof (full_uri) - 1, "%s://%s:%d%s", scheme, host, port, path);

  int ret = -1;

  struct addrinfo hints, *res = 0, *p2;
  memset(&hints, 0, sizeof hints);
  hints.ai_family = AF_UNSPEC; 
  hints.ai_socktype = SOCK_STREAM;
  char s_port[10];
  snprintf (s_port, sizeof (s_port) - 1, "%d", port);

  if ((ret = getaddrinfo (host, s_port, &hints, &res)) != 0) 
    {
    // valgrind note: getaddrinfo leaks memory if it fails, and
    //   there's nothing to free :/
    if (res) freeaddrinfo (res);
    mylog_debug ("getaddrinfo: %s", gai_strerror(ret));
    return MYERROR_NAME_LOOKUP;
    }

  int s = 1;

  for (p2 = res; p2 != NULL; p2 = p2->ai_next) 
    {
    s = socket (p2->ai_family, p2->ai_socktype, p2->ai_protocol);
    if (s < 0)
      {
      ret = errno;
      continue;
      }
    else
      {
      mylog_debug ("Connecting");
      if (connect (s, p2->ai_addr, p2->ai_addrlen) == 0)
        {
        break;
        }
      else
        {
        ret = errno;
        }
      }
    }

  freeaddrinfo (res); 

  if (s < 0 || ret != 0)
    {
    return ret;
    }

  char request[1024];
  snprintf (request, sizeof (request) - 1, "%s %s 0\r\n", host, path);
  mylog_debug ("Sending: %s", request);
  send (s, request, strlen (request), 0);

  int total_len = 0;
  char *buff = malloc (0);
  int len = 0;
  do
    {
    char b[1536] = {};
    len = recv (s, b, sizeof(b), 0);

    if (len > 0)
       {
       int old_len = total_len;
       total_len += len;
       *length = total_len;
       buff = realloc (buff, total_len + 10); // Leave room
       memcpy (buff + old_len, b, len);
       }

    } while (len > 0);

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
    if (resp == 2)
      {
      *_buff = malloc (data_len + 16);
      *length = data_len;
      memcpy (*_buff, data_start, data_len);
      char *mime = space + 1;
      strncpy (_mime, mime, CONFIG_MAX_MIME - 1);
      free (buff);
      ret = 0;
      }
    else if (resp == 3)
      {
      // Redirect
      char *redir = space + 1;
      char _redir [1024];
      snprintf (_redir, sizeof (_redir) - 1, "spartan://%s:%d%s", host, port, redir);
      // Unlike Gemini, Spartan redirects are only to the same
      //   server. So there won't be a host or scheme, only a path
      mylog_debug ("Redirect to '%s'", redir);
      redirs++;
      if (redirs < CONFIG_MAX_REDIRS)
        {
        ret = fetcher_get (_redir, _buff, length, _mime); 
        }
      else
        {
        mylog_warn ("Too many redirections");
        ret = MYERROR_TOO_MANY_REDIRS; 
        }
      free (buff);
      }
    else if (resp == 4)
      {
      ret = MYERROR_BAD_REQUEST;
      char *error = space + 1;
      mylog_warn ("Spartan client error: %s", error);
      free (buff);
      }
    else if (resp == 5)
      {
      ret = MYERROR_BAD_REQUEST;
      char *error = space + 1;
      mylog_warn ("Spartan server error: %s", error);
      free (buff);
      }
    else
      {
      free (buff);
      ret = MYERROR_BAD_RESPONSE;
      mylog_info ("Not a response that returns data");
      }
    }
  else
    {
    free (buff);
    ret = MYERROR_BAD_RESPONSE;
    mylog_info ("No status line in server response");
    } 

  close (s);

  return ret;
  }

