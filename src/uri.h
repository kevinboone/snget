/*============================================================================

  snget 

  uri.h

  Functions for parsing URIs.

  Copyright (c)2026 Kevin Boone, GPLv3.0

============================================================================*/

#pragma once

#include "config.h"

extern int uri_parse (const char *uri, char scheme[CONFIG_MAX_SCHEME], 
        char hostname[CONFIG_MAX_HOSTNAME], int *port,
        char path[CONFIG_MAX_PATH]);

