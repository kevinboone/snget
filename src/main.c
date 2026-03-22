/*============================================================================

  snget 

  main.c

  Copyright (c)2026 Kevin Boone, GPLv3.0

============================================================================*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <signal.h>
#include <string.h>
#include <errno.h>
#include <getopt.h>
#include <fcntl.h>
#include "config.h" 
#include "defs.h" 
#include "mylog.h" 
#include "myerror.h" 
#include "gemini.h" 
#include "uri.h" 
#include "fetcher.h" 

/*============================================================================
  do_help
============================================================================*/
static void do_help (void)
  {
  printf ("Usage: " APPNAME " [-hv] [-l log-level] {URI}\n");
  printf ("  -h, --help           show this message\n");
  printf ("  -l, --log-level=N    set log level, 0-4\n");
  printf ("  -o, --output=file    set output file\n");
  printf ("  -v, --version        show version\n");
  }

/*============================================================================
  do_usage
============================================================================*/
static void do_usage (void)
  {
  fprintf (stderr, "Usage: " APPNAME " [-hv] [-l log-level] [-o output-file] {URI}\n");
  fprintf (stderr, "'" APPNAME " -h' for more information\n");
  }

/*============================================================================
  do_version
============================================================================*/
static void do_version (void)
  {
  printf (APPNAME " version " VERSION "\n");
  printf ("Copyright (c)2026 Kevin Boone\n");
  printf ("Distributed under the terms of the GNU Public Licence, v3.0\n");
  }

/*============================================================================
  main 
============================================================================*/
int main (int argc, char **argv)
  {
  int ret = 0;
  int log_level = MYLOG_WARN; 
  char *output_file = NULL;
  int fd_out = -1;

  static struct option long_options[] =
    {
     {"help", no_argument, NULL, 'h'},
     {"log-level", required_argument, NULL, 'l'},
     {"output", required_argument, NULL, 'o'},
     {"version", no_argument, NULL, 'v'},
     {0, 0, 0, 0}
    };

  int opt;
  while (1)
    {
    int option_index = 0;
    opt = getopt_long (argc, argv, "hl:o:v",
      long_options, &option_index);

    if (opt == -1) break;

    switch (opt)
      {
      case 'h': do_help(); exit(0); 
      case 'l': log_level = atoi (optarg); break;
      case 'o': output_file = strdup (optarg); break;
      case 'v': do_version(); exit (0); 
      case '?': exit(0); // Bad argument
      }
    }

  mylog_level = log_level; 

  if (argc - optind != 1)
    {
    do_usage();
    exit (EXIT_FAILURE);
    }

  const char *uri = argv[optind];

  // We should be able to handle URIs in these formats...
  //const char *uri = "gemini://larsthebear.me:1965/index.gmi";
  //const char *uri = "gemini://larsthebear.me/index.gmi";
  //const char *uri = "gemini://larsthebear.me";
  //const char *uri = "gemini://larsthebear.me/";
  //const char *uri = "gemini://larsthebear.me:1965";
  //const char *uri = "gemini://larsthebear.me:1965/";
  //const char *uri = "/index.gmi";

  if (output_file)
    {
    // If the user specified an output file, try to open it
    mylog_debug ("Output file is '%s'", output_file);
    fd_out = open (output_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd_out < 0)
      {
      mylog_error ("Can't open '%s' for writing: %s", output_file, 
        strerror (errno));
      ret = errno;
      }
    }

  if (ret == 0) // Safe to proceed
    {
    char *buff = NULL;
    int len;
    char mime[CONFIG_MAX_MIME];
    MyError err = fetcher_get (uri, &buff, &len, mime);
    if (buff)
      {
      // The request got a file
      buff[len] = 0;
      mylog_info ("Received %d bytes, MIME type is '%s'", len, mime);
      // If there is an output file, write to it. Otherwise...
      if (fd_out >= 0)
        {
        write (fd_out, buff, len);
        }
      else
        {
        // If there is no output file, only write if this is a text
        //   document, or stdout is redirected
        if (strncmp (mime, "text", 4) == 0 || !isatty (STDOUT_FILENO))
          {
          printf ("%s\n", buff);
          }
        else
          {
          mylog_error (mystrerror (MYERROR_BIN_TERM));
          ret = MYERROR_BIN_TERM;
          }
        }
      free (buff);
      ret = 0;
      }
    else
      {
      // We did not get a file, so print the error message
      fprintf (stderr, "%s: %s: %s\n", argv[0], uri, mystrerror (err));
      ret = err;
      }
    }

  // Clean up
  if (output_file) free (output_file);
  if (fd_out >= 0) close (fd_out);

  // Exit code could be anything in errno.h, or the specific error 
  //   codes in myerror.h
  return ret;
  }

