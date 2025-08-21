//Gemma-7B DATASET v1.0 Category: System event logger ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_LOG_SIZE 1024
#define MAX_EVENT_NAME_LEN 256

typedef struct EventLog {
  char **events;
  int size;
  int capacity;
} EventLog;

void logEvent(EventLog *log, char *name, char *description) {
  if (log->size == log->capacity) {
    expandLog(log);
  }

  log->events[log->size] = malloc(MAX_EVENT_NAME_LEN);
  strcpy(log->events[log->size], name);

  log->events[log->size + 1] = malloc(MAX_LOG_SIZE);
  strcpy(log->events[log->size + 1], description);

  log->size++;
}

void expandLog(EventLog *log) {
  log->capacity *= 2;
  log->events = realloc(log->events, log->capacity * MAX_EVENT_NAME_LEN);
}

int main() {
  EventLog log;
  log.events = NULL;
  log.size = 0;
  log.capacity = 1;

  logEvent(&log, "System Crash", "The system crashed due to a memory leak.");
  logEvent(&log, "User Login", "User John Doe logged in.");
  logEvent(&log, "File Download", "User Jane Doe downloaded a file named 'my_file.txt'.");

  printf("Log events:\n");
  for (int i = 0; i < log.size; i++) {
    printf("Event name: %s\n", log.events[i]);
    printf("Event description: %s\n", log.events[i + 1]);
    printf("\n");
  }

  return 0;
}