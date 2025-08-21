//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the log file name
#define LOG_FILE "happy_log.txt"

// Define the log message format
#define LOG_MSG_FORMAT "%d %c %s %lu"

// Function to log a message
void log_message(int priority, char c, const char *message, unsigned long timestamp) {
  // Open the log file
  FILE *log_file = fopen(LOG_FILE, "a");

  // Check if the log file is open successfully
  if (log_file == NULL) {
    printf("Error opening log file %s\n", LOG_FILE);
    return;
  }

  // Format the log message
  char log_message[100];
  sprintf(log_message, LOG_MSG_FORMAT, priority, c, message, timestamp);

  // Print the log message to the file
  fprintf(log_file, "%s\n", log_message);

  // Close the log file
  fclose(log_file);
}

int main() {
  // Initialize the log priority levels
  int priority = 0;

  // Log a message with the highest priority
  log_message(priority++, 'E', "Error: Happy program encountered a problem!", time(NULL));

  // Log a message with a medium priority
  log_message(priority++, 'W', "Warning: Happy program noticed something strange!", time(NULL));

  // Log a message with a low priority
  log_message(priority++, 'I', "Information: Happy program just did something cool!", time(NULL));

  // Log a message with the lowest priority
  log_message(priority++, 'V', "Verbose: Happy program is running smoothly!", time(NULL));

  return 0;
}