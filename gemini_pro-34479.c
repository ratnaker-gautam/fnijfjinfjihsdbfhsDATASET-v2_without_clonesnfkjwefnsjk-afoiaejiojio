//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the log entry structure.
typedef struct log_entry {
  char *message;
  struct log_entry *next;
} log_entry;

// Create a new log entry.
log_entry *new_log_entry(char *message) {
  log_entry *entry = malloc(sizeof(log_entry));
  if (entry == NULL) {
    return NULL;
  }
  entry->message = strdup(message);
  if (entry->message == NULL) {
    free(entry);
    return NULL;
  }
  entry->next = NULL;
  return entry;
}

// Add a log entry to the end of the log.
void add_log_entry(log_entry **log, log_entry *entry) {
  if (*log == NULL) {
    *log = entry;
  } else {
    add_log_entry(&(*log)->next, entry);
  }
}

// Print the log to the console.
void print_log(log_entry *log) {
  if (log == NULL) {
    return;
  }
  printf("%s\n", log->message);
  print_log(log->next);
}

// Free the log.
void free_log(log_entry *log) {
  if (log == NULL) {
    return;
  }
  free_log(log->next);
  free(log->message);
  free(log);
}

// Main function.
int main() {
  // Create a new log.
  log_entry *log = NULL;

  // Add some log entries to the log.
  add_log_entry(&log, new_log_entry("Hello, world!"));
  add_log_entry(&log, new_log_entry("This is a log entry."));
  add_log_entry(&log, new_log_entry("This is another log entry."));

  // Print the log to the console.
  print_log(log);

  // Free the log.
  free_log(log);

  return 0;
}