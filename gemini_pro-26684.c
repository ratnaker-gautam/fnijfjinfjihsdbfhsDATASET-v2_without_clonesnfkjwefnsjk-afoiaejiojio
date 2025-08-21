//GEMINI-pro DATASET v1.0 Category: System event logger ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <signal.h>
#include <unistd.h>
#include <errno.h>

// Define the log levels.
#define LOG_LEVEL_INFO 1
#define LOG_LEVEL_WARNING 2
#define LOG_LEVEL_ERROR 3

// Define the log file name.
#define LOG_FILE_NAME "my.log"

// Define the maximum log file size.
#define MAX_LOG_FILE_SIZE 1024 * 1024

// Declare the log file descriptor.
int log_fd = -1;

// Declare the log level.
int log_level = LOG_LEVEL_INFO;

// Declare the log file size.
long log_file_size = 0;

// Function to open the log file.
int open_log_file() {
  // Open the log file.
  log_fd = open(LOG_FILE_NAME, O_WRONLY | O_CREAT | O_APPEND, 0644);
  if (log_fd == -1) {
    perror("open");
    return -1;
  }

  // Get the log file size.
  struct stat statbuf;
  if (fstat(log_fd, &statbuf) == -1) {
    perror("fstat");
    return -1;
  }
  log_file_size = statbuf.st_size;

  return 0;
}

// Function to close the log file.
int close_log_file() {
  // Close the log file.
  if (log_fd != -1) {
    close(log_fd);
    log_fd = -1;
  }

  return 0;
}

// Function to log a message.
int log_message(int level, const char *message) {
  // Check if the log file is open.
  if (log_fd == -1) {
    if (open_log_file() == -1) {
      return -1;
    }
  }

  // Check if the log file size is too large.
  if (log_file_size > MAX_LOG_FILE_SIZE) {
    // Truncate the log file.
    if (ftruncate(log_fd, 0) == -1) {
      perror("ftruncate");
      return -1;
    }

    // Reset the log file size.
    log_file_size = 0;
  }

  // Get the current time.
  time_t now = time(NULL);

  // Format the log message.
  char buffer[1024];
  strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", localtime(&now));
  sprintf(buffer + strlen(buffer), " [%s] %s", level == LOG_LEVEL_INFO ? "INFO" : level == LOG_LEVEL_WARNING ? "WARNING" : "ERROR", message);

  // Write the log message to the log file.
  if (write(log_fd, buffer, strlen(buffer)) == -1) {
    perror("write");
    return -1;
  }

  // Update the log file size.
  log_file_size += strlen(buffer);

  return 0;
}

// Function to handle the SIGINT signal.
void handle_sigint(int signo) {
  // Close the log file.
  close_log_file();

  // Exit the program.
  exit(0);
}

// Main function.
int main() {
  // Install the SIGINT signal handler.
  if (signal(SIGINT, handle_sigint) == SIG_ERR) {
    perror("signal");
    return -1;
  }

  // Open the log file.
  if (open_log_file() == -1) {
    return -1;
  }

  // Log a message.
  log_message(LOG_LEVEL_INFO, "This is an informational message.");

  // Log a warning message.
  log_message(LOG_LEVEL_WARNING, "This is a warning message.");

  // Log an error message.
  log_message(LOG_LEVEL_ERROR, "This is an error message.");

  // Close the log file.
  close_log_file();

  return 0;
}