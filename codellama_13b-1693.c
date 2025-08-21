//Code Llama-13B DATASET v1.0 Category: System event logger ; Style: accurate
/*
 * event_logger.c - a simple event logger program
 *
 * This program logs system events to a file.
 *
 * Usage:
 *  event_logger [log_file] [event_type]
 *
 *  log_file   : the file to log events to
 *  event_type : the type of event to log (e.g. "error", "warning", "info")
 *
 * Example:
 *  event_logger /var/log/myapp.log error
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_LENGTH 1024

void log_event(const char *log_file, const char *event_type, const char *message) {
  // Open the log file for writing
  FILE *log = fopen(log_file, "a");
  if (log == NULL) {
    fprintf(stderr, "Failed to open log file %s\n", log_file);
    return;
  }

  // Get the current time
  time_t t = time(NULL);
  struct tm *tm = localtime(&t);

  // Format the log entry
  char log_entry[MAX_LOG_LENGTH];
  snprintf(log_entry, MAX_LOG_LENGTH, "%s %s: %s\n", asctime(tm), event_type, message);

  // Write the log entry to the file
  fputs(log_entry, log);

  // Close the log file
  fclose(log);
}

int main(int argc, char *argv[]) {
  // Check the number of arguments
  if (argc < 3) {
    fprintf(stderr, "Usage: %s log_file event_type\n", argv[0]);
    return 1;
  }

  // Get the log file and event type from the command line arguments
  const char *log_file = argv[1];
  const char *event_type = argv[2];

  // Log the event
  log_event(log_file, event_type, "This is an example event");

  return 0;
}