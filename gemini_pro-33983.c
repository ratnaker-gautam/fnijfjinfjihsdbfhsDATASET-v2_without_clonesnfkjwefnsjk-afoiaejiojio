//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the log level enum
typedef enum {
  LOG_LEVEL_DEBUG,
  LOG_LEVEL_INFO,
  LOG_LEVEL_WARNING,
  LOG_LEVEL_ERROR,
  LOG_LEVEL_FATAL
} log_level;

// Define the log message struct
typedef struct {
  log_level level;
  char *message;
  time_t timestamp;
} log_message;

// Define the log file pointer
FILE *log_file;

// Open the log file
void open_log_file() {
  log_file = fopen("log.txt", "w");
  if (log_file == NULL) {
    perror("Error opening log file");
    exit(1);
  }
}

// Close the log file
void close_log_file() {
  fclose(log_file);
}

// Write a log message to the file
void write_log_message(log_message *message) {
  fprintf(log_file, "%s %s\n", message->message, ctime(&message->timestamp));
}

// Recursively print the log messages
void print_log_messages(log_message *messages, int count) {
  if (count == 0) {
    return;
  }

  write_log_message(&messages[count - 1]);
  print_log_messages(messages, count - 1);
}

// Main function
int main() {
  // Open the log file
  open_log_file();

  // Create a log message
  log_message message;
  message.level = LOG_LEVEL_INFO;
  message.message = "This is an info message";
  message.timestamp = time(NULL);

  // Write the log message to the file
  write_log_message(&message);

  // Create a log message array
  log_message messages[10];

  // Fill the log message array
  for (int i = 0; i < 10; i++) {
    messages[i].level = LOG_LEVEL_INFO;
    messages[i].message = "This is an info message";
    messages[i].timestamp = time(NULL);
  }

  // Recursively print the log messages
  print_log_messages(messages, 10);

  // Close the log file
  close_log_file();

  return 0;
}