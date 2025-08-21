//GEMINI-pro DATASET v1.0 Category: System event logger ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <time.h>
#include <syslog.h>
#include <string.h>

#define MAX_MSG_SIZE 1024

// Define the custom event types
typedef enum {
  EVENT_INFO,
  EVENT_WARNING,
  EVENT_ERROR
} event_type;

// Define the custom event logger function
void event_logger(event_type type, const char *format, ...) {
  // Get the current time
  time_t t = time(NULL);
  struct tm *tm = localtime(&t);

  // Open the system log file
  openlog("my_app", LOG_PID | LOG_CONS, LOG_USER);

  // Format the log message
  char msg[MAX_MSG_SIZE];
  va_list args;
  va_start(args, format);
  vsnprintf(msg, MAX_MSG_SIZE, format, args);
  va_end(args);

  // Log the message to the system log
  switch (type) {
    case EVENT_INFO:
      syslog(LOG_INFO, "[%s] %s", asctime(tm), msg);
      break;
    case EVENT_WARNING:
      syslog(LOG_WARNING, "[%s] %s", asctime(tm), msg);
      break;
    case EVENT_ERROR:
      syslog(LOG_ERR, "[%s] %s", asctime(tm), msg);
      break;
  }

  // Close the system log file
  closelog();
}

// Example usage
int main() {
  // Log an info message
  event_logger(EVENT_INFO, "Application started");

  // Log a warning message
  event_logger(EVENT_WARNING, "Invalid user input");

  // Log an error message
  event_logger(EVENT_ERROR, "Database connection failed");

  return 0;
}