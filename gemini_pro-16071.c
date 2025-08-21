//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_ENTRIES 100
#define MAX_LOG_ENTRY_SIZE 100

int main() {
  // Initialize the log file
  FILE *log_file = fopen("intrusion_log.txt", "w");
  if (log_file == NULL) {
    fprintf(stderr, "Error opening log file\n");
    return 1;
  }

  // Initialize the log entries
  char log_entries[MAX_LOG_ENTRIES][MAX_LOG_ENTRY_SIZE];
  int num_log_entries = 0;

  // Main loop
  while (1) {
    // Check for new log entries
    char buffer[MAX_LOG_ENTRY_SIZE];
    if (fgets(buffer, MAX_LOG_ENTRY_SIZE, stdin) == NULL) {
      break;
    }

    // Parse the log entry
    char *timestamp = strtok(buffer, " ");
    char *source = strtok(NULL, " ");
    char *message = strtok(NULL, "\n");

    // Check if the log entry is valid
    if (timestamp == NULL || source == NULL || message == NULL) {
      fprintf(stderr, "Invalid log entry: %s\n", buffer);
      continue;
    }

    // Add the log entry to the log file
    fprintf(log_file, "%s %s %s\n", timestamp, source, message);

    // Check if the log entry is an intrusion attempt
    if (strstr(message, "intrusion attempt") != NULL) {
      // Add the log entry to the log entries array
      strcpy(log_entries[num_log_entries++], buffer);

      // Print a warning message
      printf("WARNING: Intrusion attempt detected from %s at %s!\n", source, timestamp);
    }
  }

  // Close the log file
  fclose(log_file);

  // Print the log entries
  for (int i = 0; i < num_log_entries; i++) {
    printf("%s\n", log_entries[i]);
  }

  return 0;
}