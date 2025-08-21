//Code Llama-13B DATASET v1.0 Category: System event logger ; Style: relaxed
// System Event Logger Example Program

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 100
#define MAX_EVENT_LENGTH 100

// Event structure
typedef struct {
  char event[MAX_EVENT_LENGTH];
  time_t timestamp;
} Event;

// Event log structure
typedef struct {
  Event events[MAX_EVENTS];
  int num_events;
} EventLog;

// Initialize event log
void init_event_log(EventLog* log) {
  log->num_events = 0;
}

// Add event to event log
void add_event(EventLog* log, char* event) {
  if (log->num_events >= MAX_EVENTS) {
    printf("Error: Event log is full\n");
    return;
  }
  strcpy(log->events[log->num_events].event, event);
  log->events[log->num_events].timestamp = time(NULL);
  log->num_events++;
}

// Print event log
void print_event_log(EventLog* log) {
  printf("Event Log:\n");
  for (int i = 0; i < log->num_events; i++) {
    printf("%s\t%s\n", ctime(&log->events[i].timestamp), log->events[i].event);
  }
}

int main() {
  EventLog log;
  init_event_log(&log);
  add_event(&log, "Hello, world!");
  add_event(&log, "Goodbye, world!");
  print_event_log(&log);
  return 0;
}