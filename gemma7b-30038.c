//Gemma-7B DATASET v1.0 Category: System event logger ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_LOG_SIZE 1024
#define MAX_EVENT_SIZE 256

typedef struct EventLog {
  char **events;
  int size;
  int capacity;
} EventLog;

void log_event(EventLog *log, const char *event)
{
  if (log->size == log->capacity) {
    log_expand(log);
  }

  log->events[log->size++] = strdup(event);
}

void log_expand(EventLog *log)
{
  int new_size = log->size * 2;
  char **new_events = malloc(new_size * sizeof(char *));

  for (int i = 0; i < log->size; i++) {
    new_events[i] = log->events[i];
  }

  free(log->events);

  log->events = new_events;
  log->capacity = new_size;
}

int main()
{
  EventLog log;
  log.events = malloc(MAX_LOG_SIZE * sizeof(char *));
  log.size = 0;
  log.capacity = MAX_LOG_SIZE;

  log_event(&log, "System boot");
  log_event(&log, "User logged in");
  log_event(&log, "Process started");
  log_event(&log, "File created");

  for (int i = 0; i < log.size; i++) {
    printf("%s\n", log.events[i]);
  }

  return 0;
}