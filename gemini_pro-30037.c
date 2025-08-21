//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <time.h>

#define LOG_MAX_SIZE 1024
#define LOG_MAX_ENTRIES 100

typedef struct {
  time_t timestamp;
  int level;
  char message[LOG_MAX_SIZE];
} log_entry;

log_entry log[LOG_MAX_ENTRIES];
int log_index = 0;

void log_init() {
  log_index = 0;
}

void log_entry_create(int level, char *message) {
  if (log_index >= LOG_MAX_ENTRIES) {
    printf("Log is full, cannot add new entry.\n");
    return;
  }

  log[log_index].timestamp = time(NULL);
  log[log_index].level = level;
  strcpy(log[log_index].message, message);
  log_index++;
}

void log_entry_print(log_entry *entry) {
  char *level_str;
  switch (entry->level) {
    case 0:
      level_str = "DEBUG";
      break;
    case 1:
      level_str = "INFO";
      break;
    case 2:
      level_str = "WARNING";
      break;
    case 3:
      level_str = "ERROR";
      break;
    case 4:
      level_str = "FATAL";
      break;
    default:
      level_str = "UNKNOWN";
      break;
  }

  printf("[%s] %s\n", level_str, entry->message);
}

int main() {
  log_init();

  // Add some log entries
  log_entry_create(0, "This is a debug message.");
  log_entry_create(1, "This is an info message.");
  log_entry_create(2, "This is a warning message.");
  log_entry_create(3, "This is an error message.");
  log_entry_create(4, "This is a fatal message.");

  // Print the log entries
  for (int i = 0; i < log_index; i++) {
    log_entry_print(&log[i]);
  }

  return 0;
}