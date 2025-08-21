//Code Llama-13B DATASET v1.0 Category: System event logger ; Style: Ada Lovelace
/*
 * Example C System Event Logger
 *
 * This program logs system events to a file
 *
 * Usage:
 *   ./system_event_logger [log_file_path]
 *
 * Example:
 *   ./system_event_logger /var/log/system_events.log
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>

#define LOG_FILE_PATH "/var/log/system_events.log"

int main(int argc, char *argv[]) {
  // Check for the log file path argument
  if (argc < 2) {
    fprintf(stderr, "Usage: %s [log_file_path]\n", argv[0]);
    return 1;
  }

  // Open the log file for writing
  FILE *log_file = fopen(argv[1], "a");
  if (log_file == NULL) {
    perror("Error opening log file");
    return 1;
  }

  // Set the log file to append mode
  setvbuf(log_file, NULL, _IOLBF, 0);

  // Set the log file format
  char log_file_format[256] = "%Y-%m-%d %H:%M:%S.%f";

  // Get the current time
  struct timeval tv;
  gettimeofday(&tv, NULL);

  // Get the current date and time
  struct tm *tm = localtime(&tv.tv_sec);
  strftime(log_file_format, sizeof(log_file_format), log_file_format, tm);

  // Write the log message to the file
  fprintf(log_file, "%s.%03d: %s\n", log_file_format, (int)tv.tv_usec / 1000, "System event occurred");

  // Close the log file
  fclose(log_file);

  return 0;
}