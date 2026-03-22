/*============================================================================

  snget 

  uri.c

  Functions for parsing URIs.

  Copyright (c)2026 Kevin Boone, GPLv3.0

============================================================================*/

#include <stdio.h>
#include "config.h"

/*============================================================================

  uri_parse

============================================================================*/
int uri_parse (const char *uri, char scheme[CONFIG_MAX_SCHEME], 
        char hostname[CONFIG_MAX_HOSTNAME], int *port,
        char path[CONFIG_MAX_PATH])
  {
  if (!uri[0]) return -1; // Empty URI

  hostname[0] = 0; scheme[0] = 0; path[0] = 0; *port = 0; 

  //"gemini://larsthebear.me:1965/index.gmi"
  if (sscanf (uri, "%[^:]%*[:/]%[^:]:%d%s", scheme, hostname, port, path) != 4)
    {
    hostname[0] = 0; scheme[0] = 0; path[0] = 0; *port = 0; 

    //"gemini://larsthebear.me/index.gmi"
    if (sscanf (uri, "%[^:]%*[:/]%[^/]%s", scheme, hostname, path) != 3) 
      {
      hostname[0] = 0; scheme[0] = 0; path[0] = 0; *port = 0; 

      //"gemini://larsthebear.me:1965"
      if (sscanf (uri, "%[^:]%*[:/]%[^:]:%d", scheme, hostname, port) != 3) 
	{
	//"gemini://larsthebear.me"
	if (sscanf (uri, "%[^:]%*[:/]%[^:]", scheme, hostname) != 2) 
	  {
	  hostname[0] = 0; scheme[0] = 0; path[0] = 0; *port = 0; 

	  // /path
	  if (sscanf (uri, "%s", path) != 1) 
	    {
	    hostname[0] = 0; scheme[0] = 0; path[0] = 0; *port = 0; 
	    }
	  }
        }
      }
    }
  return 0;
  }

