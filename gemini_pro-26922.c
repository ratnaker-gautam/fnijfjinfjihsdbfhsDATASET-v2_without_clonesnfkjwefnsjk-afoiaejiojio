//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Initialize the log file
FILE *log_file;

// Log levels
enum log_level {
  LOG_LEVEL_ERROR = 0,
  LOG_LEVEL_WARN,
  LOG_LEVEL_INFO,
  LOG_LEVEL_DEBUG,
  LOG_LEVEL_TRACE
};

// Log message struct
struct log_message {
  enum log_level level;
  char *message;
  char *timestamp;
  char *source;
};

// Open the log file
void log_open(char *filename) {
  log_file = fopen(filename, "a");
  if (log_file == NULL) {
    perror("Error opening log file");
    exit(1);
  }
}

// Close the log file
void log_close() {
  fclose(log_file);
}

// Log a message
void log_message(enum log_level level, char *message) {
  // Get the current timestamp
  time_t timestamp = time(NULL);
  struct tm *tm = localtime(&timestamp);
  char timestamp_str[100];
  strftime(timestamp_str, sizeof(timestamp_str), "%Y-%m-%d %H:%M:%S", tm);

  // Get the source of the message
  char *source = __FILE__;

  // Create the log message
  struct log_message log_message = {level, message, timestamp_str, source};

  // Write the log message to the file
  fprintf(log_file, "%s [%s] [%s] %s\n", log_message.timestamp, log_message.source, log_message.level, log_message.message);
}

// Log an error message
void log_error(char *message) {
  log_message(LOG_LEVEL_ERROR, message);
}

// Log a warning message
void log_warn(char *message) {
  log_message(LOG_LEVEL_WARN, message);
}

// Log an info message
void log_info(char *message) {
  log_message(LOG_LEVEL_INFO, message);
}

// Log a debug message
void log_debug(char *message) {
  log_message(LOG_LEVEL_DEBUG, message);
}

// Log a trace message
void log_trace(char *message) {
  log_message(LOG_LEVEL_TRACE, message);
}

// Main function
int main() {
  // Open the log file
  log_open("log.txt");

  // Log a series of messages
  log_error("Error message");
  log_warn("Warning message");
  log_info("Info message");
  log_debug("Debug message");
  log_trace("Trace message");

  // Close the log file
  log_close();

  return 0;
}