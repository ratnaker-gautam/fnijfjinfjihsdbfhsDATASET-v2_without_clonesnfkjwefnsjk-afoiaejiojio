//Gemma-7B DATASET v1.0 Category: System event logger ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LOG_SIZE 1024

typedef struct EventLog {
  char *events;
  int size;
  int capacity;
} EventLog;

EventLog *log_init(int capacity) {
  EventLog *log = malloc(sizeof(EventLog));
  log->events = malloc(capacity * MAX_LOG_SIZE);
  log->size = 0;
  log->capacity = capacity;
  return log;
}

void log_add(EventLog *log, char *event) {
  time_t t = time(NULL);
  struct tm *tm = localtime(&t);
  char timestamp[100];
  strftime(timestamp, 100, "%Y-%m-%d %H:%M:%S", tm);
  event = strcat(event, ", timestamp: ");
  event = strcat(event, timestamp);
  event = strcat(event, "\n");
  log->events[log->size++] = event;
  if (log->size == log->capacity) {
    log_flush(log);
  }
}

void log_flush(EventLog *log) {
  FILE *fp = fopen("event.log", "a");
  for (int i = 0; i < log->size; i++) {
    fprintf(fp, "%s", log->events[i]);
  }
  fclose(fp);
  log->size = 0;
}

int main() {
  EventLog *log = log_init(10);
  log_add(log, "System started");
  log_add(log, "User logged in");
  log_add(log, "File downloaded");
  log_flush(log);

  return 0;
}