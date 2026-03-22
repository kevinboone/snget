/*============================================================================

  snget 

  fetcher.c

  The main URI fetcher. It just delegates to the protocol-specific
    fetcher, depending on the URI scheme.

  Copyright (c)2026 Kevin Boone, GPLv3.0

============================================================================*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include "config.h" 
#include "defs.h" 
#include "mylog.h" 
#include "myerror.h" 
#include "gemini.h" 
#include "spartan.h" 
#include "nex.h" 
#include "gopher.h" 
#include "finger.h" 
#include "uri.h" 
#include "fetcher.h" 

/*============================================================================
  fetcher_get
============================================================================*/
MyError fetcher_get (const char *uri, char **buff, int *length, 
     char mime[CONFIG_MAX_MIME])
  {
  mylog_debug ("fetcher_get '%s'", uri);
  MyError ret = 0;
  char hostname[CONFIG_MAX_HOSTNAME];
  char path[CONFIG_MAX_PATH];
  char scheme[CONFIG_MAX_SCHEME];
  int port = 0;

  if (uri_parse (uri, scheme, hostname, &port, path) == 0)
    {
    //if (!path[0]) { strcpy (path, "/"); }
    mylog_debug ("scheme: '%s'", scheme);
    mylog_debug ("host: '%s'", hostname);
    mylog_debug ("Port: '%d'", port);
    mylog_debug ("Path : '%s'", path);
    if (strcmp (scheme, "gemini") == 0)
      {
      ret = gemini_get (scheme, hostname, port, path, buff, length, mime, 0);
      }
    else if (strcmp (scheme, "spartan") == 0)
      {
      ret = spartan_get (scheme, hostname, port, path, buff, length, mime, 0);
      }
    else if (strcmp (scheme, "nex") == 0)
      {
      ret = nex_get (scheme, hostname, port, path, buff, length, mime, 0);
      }
    else if (strcmp (scheme, "gopher") == 0)
      {
      ret = gopher_get (scheme, hostname, port, path, buff, length, mime, 0);
      }
    else if (strcmp (scheme, "finger") == 0)
      {
      ret = finger_get (scheme, hostname, port, path, buff, length, mime, 0);
      }
    else
      {
      mylog_debug ("Unsupported scheme '%s'", scheme);
      ret = MYERROR_UNSUPPORTED_SCHEME;
      }
    }
  else
    {
    mylog_debug ("Can't parse URI '%s'", uri);
    return MYERROR_BAD_URI;
    }
  return ret;
  }


