/*============================================================================

  snget 

  nex.h

  Fetcher for the Nightfall Express protocol.

  Copyright (c)2025 Kevin Boone, GPLv3.0

============================================================================*/

#pragma once

#include "myerror.h"

// I don't know if nex has an "official" MIME type, but we have
//   to call it something.
#define NEX_MIME_TYPE "text/nex"

extern MyError nex_get (const char *scheme, const char *host, int port, 
     const char *path, char **_buff, int *length, char _mime[CONFIG_MAX_MIME], 
     int redirs);

