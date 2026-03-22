/*============================================================================

  snget 

  myerror.h 

  Custom error codes.

  Copyright (c)2026 Kevin Boone, GPLv3.0

============================================================================*/

#pragma once
typedef enum _MyError
  {
  MYERROR_OK = 0,
  MYERROR_INIT_SSL = 1000, 
  MYERROR_CONNECT = 1001,
  MYERROR_HANDSHAKE = 1002,
  MYERROR_BAD_RESPONSE = 1003,
  MYERROR_UNSUPPORTED_SCHEME = 1004,
  MYERROR_NOT_FOUND = 1005,
  MYERROR_TOO_MANY_REDIRS = 1006,
  MYERROR_BAD_URI = 1007,
  MYERROR_NAME_LOOKUP = 1008,
  MYERROR_BAD_REQUEST = 1009,
  MYERROR_BIN_TERM = 1010,
  } MyError;

#define MYERROR_FIRST MYERROR_INIT_SSL

extern const char *mystrerror (MyError err);
