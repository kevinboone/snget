/*============================================================================

  snget 

  text.c

  Utilities for handling text

  Copyright (c)2026 Kevin Boone, GPLv3.0

============================================================================*/

#include "defs.h"
#include "text.h"

// Maximum number of characters to sample when guessing whether something
//   is ASCII text or not
#define TEXT_SAMPLE_SIZE 512 

/*============================================================================

  text_is_ascii

============================================================================*/
BOOL text_is_ascii (const char *s, int len)
  {
  int size = len < TEXT_SAMPLE_SIZE ? len : TEXT_SAMPLE_SIZE;
  int alphas = 0;
  for (int i = 0; i < size; i++)
    {
    char c = s[i];
    if((c >= 65 && c <= 90) || (c >= 97 && c <= 122))
      alphas++;
    }
  if (alphas * 100 / size > 20) // 20% cut-off
    return TRUE;
  return FALSE;
  }


