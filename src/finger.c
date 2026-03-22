/*============================================================================

  snget 

  finger.c

  Handler for Finger requests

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
#include "finger.h" 
#include "text.h" 

/*============================================================================

  finger_get

============================================================================*/
MyError finger_get (const char *scheme, const char *host, int port, 
     const char *path, char **_buff, int *length, 
     char _mime[CONFIG_MAX_MIME], int redirs)
  {
  if (port == 0) port = 79;
  mylog_debug ("finger_get() host=%s port=%d path=%s", host, port, path);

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
  if (path[0] == '/')
    snprintf (request, sizeof (request) - 1, "%s\r\n", path + 1);
  else
    snprintf (request, sizeof (request) - 1, "%s\r\n", path);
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

  *_buff = buff;
  if (text_is_ascii (buff, total_len))
    strcpy (_mime, "text/plain");
  else
    strcpy (_mime, "application/octet-stream");

  close (s);

  return ret;
  }

