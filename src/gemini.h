/*============================================================================

  snget 

  gemini.h

  Fetcher for Gemini protocol.

  Copyright (c)2026 Kevin Boone, GPLv3.0

============================================================================*/

#pragma once

#include "myerror.h"

extern MyError gemini_get (const char *scheme, const char *host, int port, 
     const char *path, char **_buff, int *length, char _mime[CONFIG_MAX_MIME], 
     int redirs);

