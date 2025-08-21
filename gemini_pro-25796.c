//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

// Define the file to monitor
#define FILE_TO_MONITOR "/etc/passwd"

// Define the interval (in seconds) to check the file
#define CHECK_INTERVAL 60

// Define the maximum number of consecutive failures before triggering an alert
#define MAX_FAILURES 3

// Define the alert message
#define ALERT_MESSAGE "Intrusion detected! The file %s has been modified."

// Main function
int main() {
  // Get the current file size
  struct stat buf;
  if (stat(FILE_TO_MONITOR, &buf) != 0) {
    perror("stat");
    exit(1);
  }
  off_t current_size = buf.st_size;

  // Initialize the failure count
  int failure_count = 0;

  // Loop forever
  while (1) {
    // Check the file size again
    if (stat(FILE_TO_MONITOR, &buf) != 0) {
      perror("stat");
      exit(1);
    }
    off_t new_size = buf.st_size;

    // If the file size has changed, trigger an alert
    if (new_size != current_size) {
      printf(ALERT_MESSAGE, FILE_TO_MONITOR);
      failure_count++;
    } else {
      failure_count = 0;
    }

    // If the failure count exceeds the maximum, exit the program
    if (failure_count >= MAX_FAILURES) {
      exit(1);
    }

    // Sleep for the specified interval
    sleep(CHECK_INTERVAL);

    // Update the current file size
    current_size = new_size;
  }

  return 0;
}