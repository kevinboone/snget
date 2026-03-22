/*============================================================================

  snget 

  myerror.c 

  Functions for displaying custom error messages.

  Copyright (c)2025 Kevin Boone, GPLv3.0

============================================================================*/

#include <string.h> 
#include <errno.h> 
#include "myerror.h"

/*============================================================================

  mystrerror 

============================================================================*/

const char *mystrerror (MyError err)
  {
  if ((int)err < MYERROR_FIRST)
    {
    return strerror (err);
    }

  switch (err)
    {
    case MYERROR_OK: return "OK";
    case MYERROR_INIT_SSL: return "Can't initialize SSL";
    case MYERROR_CONNECT: return "Can't connect";
    case MYERROR_HANDSHAKE: return "TLS handshake failed";
    case MYERROR_BAD_RESPONSE: return "Invalid response";
    case MYERROR_UNSUPPORTED_SCHEME: return "Unsupported scheme";
    case MYERROR_NOT_FOUND: return "Not found";
    case MYERROR_TOO_MANY_REDIRS: return "Too many redirections";
    case MYERROR_BAD_URI: return "Bad URI";
    case MYERROR_NAME_LOOKUP: return "Name lookup error";
    case MYERROR_BAD_REQUEST: return "Bad request";
    case MYERROR_BIN_TERM: return "Won't send binary data to a terminal";
    }
  return "Unknown error";
  }


