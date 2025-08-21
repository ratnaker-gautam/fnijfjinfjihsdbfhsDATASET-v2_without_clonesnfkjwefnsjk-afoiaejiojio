//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define some fancy colors for our log messages
#define COLOR_RED "\x1b[31m"
#define COLOR_GREEN "\x1b[32m"
#define COLOR_YELLOW "\x1b[33m"
#define COLOR_BLUE "\x1b[34m"
#define COLOR_MAGENTA "\x1b[35m"
#define COLOR_CYAN "\x1b[36m"
#define COLOR_WHITE "\x1b[37m"
#define COLOR_RESET "\x1b[0m"

// Define the log levels
#define LOG_LEVEL_ERROR 0
#define LOG_LEVEL_WARN 1
#define LOG_LEVEL_INFO 2
#define LOG_LEVEL_DEBUG 3

// Define the log function
void log(int level, const char* message) {
  // Choose the appropriate color based on the log level
  const char* color = COLOR_RESET;
  switch (level) {
    case LOG_LEVEL_ERROR:
      color = COLOR_RED;
      break;
    case LOG_LEVEL_WARN:
      color = COLOR_YELLOW;
      break;
    case LOG_LEVEL_INFO:
      color = COLOR_GREEN;
      break;
    case LOG_LEVEL_DEBUG:
      color = COLOR_BLUE;
      break;
  }

  // Print the log message with the appropriate color
  printf("%s%s%s\n", color, message, COLOR_RESET);
}

int main() {
  // Log a message at each log level
  log(LOG_LEVEL_ERROR, "Oh no! An error has occurred!");
  log(LOG_LEVEL_WARN, "Warning: Something unexpected happened.");
  log(LOG_LEVEL_INFO, "FYI: Here's some useful information.");
  log(LOG_LEVEL_DEBUG, "Debug: Here are some technical details.");

  return 0;
}