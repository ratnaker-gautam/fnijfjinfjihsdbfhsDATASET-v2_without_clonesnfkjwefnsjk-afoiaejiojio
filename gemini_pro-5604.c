//GEMINI-pro DATASET v1.0 Category: System event logger ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <syslog.h>
#include <string.h>

// Define the name of the current user.
#define CURRENT_USER getlogin()

// Define the maximum length of a log message.
#define MAX_LOG_MESSAGE_LENGTH 1024

// Define the path to the system log file.
#define SYSTEM_LOG_FILE "/var/log/syslog"

// Define the types of log messages.
#define LOG_INFO 1
#define LOG_WARNING 2
#define LOG_ERROR 3

// Define the names of the log types.
char *log_type_names[] = {"INFO", "WARNING", "ERROR"};

// Declare the function to write a log message.
void write_log_message(int type, char *message);

// Define the main function.
int main(void) {
  // Initialize the random number generator.
  srand(time(NULL));

  // Generate a random number.
  int random_number = rand() % 100;

  // Write a log message.
  if (random_number < 50) {
    write_log_message(LOG_INFO, "This is an informational message.");
  } else if (random_number < 75) {
    write_log_message(LOG_WARNING, "This is a warning message.");
  } else {
    write_log_message(LOG_ERROR, "This is an error message.");
  }

  return 0;
}

// Define the function to write a log message.
void write_log_message(int type, char *message) {
  // Open the system log file.
  FILE *log_file = fopen(SYSTEM_LOG_FILE, "a");
  if (log_file == NULL) {
    perror("fopen");
    exit(EXIT_FAILURE);
  }

  // Get the current time.
  time_t current_time = time(NULL);
  struct tm *current_time_info = localtime(&current_time);

  // Format the log message.
  char log_message[MAX_LOG_MESSAGE_LENGTH];
  snprintf(log_message, MAX_LOG_MESSAGE_LENGTH, "[%s] %s: %s", CURRENT_USER, log_type_names[type - 1], message);

  // Write the log message to the system log file.
  fprintf(log_file, "%s\n", log_message);

  // Close the system log file.
  fclose(log_file);
}