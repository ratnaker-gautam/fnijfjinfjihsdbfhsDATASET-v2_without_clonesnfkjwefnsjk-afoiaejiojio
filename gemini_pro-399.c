//GEMINI-pro DATASET v1.0 Category: System event logger ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <syslog.h>
#include <time.h>
#include <unistd.h>

// Define a custom severity level for our events.
#define EVENT_CUSTOM_SEVERITY LOG_NOTICE

// Define a custom facility for our events.
#define EVENT_CUSTOM_FACILITY LOG_USER

// Define a custom tag for our events.
#define EVENT_CUSTOM_TAG "CustomEventLogger"

// Define the maximum size of our event message.
#define EVENT_MAX_MESSAGE_SIZE 1024

// Open the system event log.
int open_syslog() {
  // Set the log options.
  setlogmask(LOG_UPTO(EVENT_CUSTOM_SEVERITY));
  openlog(EVENT_CUSTOM_TAG, LOG_CONS | LOG_PID, EVENT_CUSTOM_FACILITY);
  return 0;
}

// Close the system event log.
int close_syslog() {
  closelog();
  return 0;
}

// Log an event to the system event log.
int log_event(int severity, const char *message) {
  // Check if the message is too long.
  if (strlen(message) > EVENT_MAX_MESSAGE_SIZE) {
    fprintf(stderr, "Error: message too long (%d characters, maximum is %d).\n", strlen(message), EVENT_MAX_MESSAGE_SIZE);
    return -1;
  }

  // Log the event.
  syslog(severity, "%s", message);
  return 0;
}

// Main function.
int main() {
  // Open the system event log.
  open_syslog();

  // Log a few events.
  log_event(LOG_INFO, "Informational event.");
  log_event(LOG_WARNING, "Warning event.");
  log_event(LOG_ERR, "Error event.");
  log_event(EVENT_CUSTOM_SEVERITY, "Custom severity event.");

  // Close the system event log.
  close_syslog();

  return 0;
}