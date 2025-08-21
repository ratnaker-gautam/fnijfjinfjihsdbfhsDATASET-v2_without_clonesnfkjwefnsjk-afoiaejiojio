//GEMINI-pro DATASET v1.0 Category: System event logger ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <unistd.h>
#include <inttypes.h>

// Define the event types
#define EVENT_TYPE_INFO 0
#define EVENT_TYPE_WARNING 1
#define EVENT_TYPE_ERROR 2

// Define the maximum length of an event message
#define MAX_EVENT_MESSAGE_LENGTH 1024

// Define the name of the event log file
#define EVENT_LOG_FILE "event.log"

// Define the format of the event log file
#define EVENT_LOG_FORMAT "%d;%d;%s\n"

// Declare the event logger function
void event_logger(int type, const char *message);

// Define the main function
int main(int argc, char **argv) {
  // Check if the event log file exists
  if (access(EVENT_LOG_FILE, F_OK) == -1) {
    // If the event log file does not exist, create it
    int fd = open(EVENT_LOG_FILE, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
      perror("open");
      return EXIT_FAILURE;
    }
    close(fd);
  }

  // Log an info event
  event_logger(EVENT_TYPE_INFO, "This is an info event");

  // Log a warning event
  event_logger(EVENT_TYPE_WARNING, "This is a warning event");

  // Log an error event
  event_logger(EVENT_TYPE_ERROR, "This is an error event");

  return EXIT_SUCCESS;
}

// Define the event logger function
void event_logger(int type, const char *message) {
  // Get the current time
  time_t now = time(NULL);

  // Format the event message
  char event_message[MAX_EVENT_MESSAGE_LENGTH];
  snprintf(event_message, MAX_EVENT_MESSAGE_LENGTH, EVENT_LOG_FORMAT, (int)now, type, message);

  // Open the event log file
  int fd = open(EVENT_LOG_FILE, O_WRONLY | O_APPEND);
  if (fd == -1) {
    perror("open");
    return;
  }

  // Write the event message to the event log file
  write(fd, event_message, strlen(event_message));

  // Close the event log file
  close(fd);
}