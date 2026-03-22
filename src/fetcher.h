/*============================================================================

  snget 

  fetcher.h 

  Copyright (c)2026 Kevin Boone, GPLv3.0

============================================================================*/

#pragma once

#include "config.h"
#include "myerror.h"

/** Make the request for the specified URI, return a result in buff if
    there is one. buff will be allocated, and must be free if non-zero.
    If buff is zero, the function should have returned a non-zero
    error code. The function also writes the response length and the
    MIME type. Callers must not assume that buff will be zero-terminated,
    and it might not be text. */ 
extern MyError fetcher_get (const char *uri, char **_buff, int *length, 
     char _mime[CONFIG_MAX_MIME]);

