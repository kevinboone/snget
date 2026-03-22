/*============================================================================

  snget 

  config.h

  General configuration and limits

  Copyright (c)2026 Kevin Boone, GPLv3.0

============================================================================*/

#pragma once

// Maximum number of redirections we will follow
#define CONFIG_MAX_REDIRS 3

// Longest MIME type we will accept. Got to have some limit, to avoid
//   buffer overruns
#define CONFIG_MAX_MIME 64

// Longest hostname we will accept
#define CONFIG_MAX_HOSTNAME 64

// Longest URI path we will accept
#define CONFIG_MAX_PATH 1024 

// Longest URI scheme we will accept
#define CONFIG_MAX_SCHEME 32 

// Longest possible URI
#define CONFIG_MAX_URL (CONFIG_MAX_SCHEME + CONFIG_MAX_HOSTNAME + CONFIG_MAX_PATH + 100)
