//Gemma-7B DATASET v1.0 Category: System event logger ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LOG_SIZE 1024

typedef struct EventLog {
  char data[LOG_SIZE];
  int head;
  int tail;
} EventLog;

EventLog eventLog;

void logEvent(char *event) {
  time_t timestamp = time(NULL);
  char timestampStr[20];
  strftime(timestampStr, sizeof(timestampStr), "%Y-%m-%d %H:%M:%S", localtime(&timestamp));

  eventLog.head = (eventLog.head + 1) % LOG_SIZE;
  eventLog.tail = (eventLog.tail + 1) % LOG_SIZE;

  sprintf(eventLog.data + eventLog.head * LOG_SIZE, "%s (%s) - %s\n", timestampStr, event, eventLog.data + eventLog.tail * LOG_SIZE);

  if (eventLog.head == eventLog.tail) {
    // Log full, need to rollover
    rolloverEventLog();
  }
}

void rolloverEventLog() {
  // Copy data from the old log to the new log
  memcpy(eventLog.data, eventLog.data + eventLog.tail * LOG_SIZE, eventLog.tail * LOG_SIZE);

  // Reset the head and tail pointers
  eventLog.head = 0;
  eventLog.tail = eventLog.tail - 1;
}

int main() {
  // Initialize the event log
  eventLog.head = 0;
  eventLog.tail = 0;

  // Log some events
  logEvent("User logged in");
  logEvent("User purchased a book");
  logEvent("User added a book to their cart");

  // Print the event log
  printf("Event Log:\n");
  for (int i = 0; i < eventLog.tail; i++) {
    printf("%s\n", eventLog.data + eventLog.head * LOG_SIZE);
  }

  return 0;
}