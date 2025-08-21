//Falcon-180B DATASET v1.0 Category: System event logger ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENT_LENGTH 256
#define MAX_LOG_LENGTH 1000

typedef struct {
  char event[MAX_EVENT_LENGTH];
  time_t timestamp;
} Event;

typedef struct {
  Event log[MAX_LOG_LENGTH];
  int current_index;
} Logger;

void init_logger(Logger *logger) {
  logger->current_index = 0;
  memset(logger->log, 0, sizeof(Event) * MAX_LOG_LENGTH);
}

void log_event(Logger *logger, char *event) {
  strncpy(logger->log[logger->current_index].event, event, MAX_EVENT_LENGTH);
  logger->log[logger->current_index].timestamp = time(NULL);
  logger->current_index++;
  if (logger->current_index >= MAX_LOG_LENGTH) {
    logger->current_index = 0;
  }
}

void print_log(Logger *logger) {
  printf("Log:\n");
  for (int i = 0; i < MAX_LOG_LENGTH; i++) {
    if (logger->log[i].timestamp == 0) {
      break;
    }
    printf("%s - %ld\n", logger->log[i].event, logger->log[i].timestamp);
  }
}

int main() {
  Logger logger;
  init_logger(&logger);

  log_event(&logger, "Program started");

  int choice;
  while (1) {
    printf("Enter your choice:\n1. Log an event\n2. Print log\n3. Exit\n");
    scanf("%d", &choice);

    switch (choice) {
      case 1:
        char event[MAX_EVENT_LENGTH];
        printf("Enter event: ");
        scanf("%s", event);
        log_event(&logger, event);
        break;
      case 2:
        print_log(&logger);
        break;
      case 3:
        exit(0);
      default:
        printf("Invalid choice\n");
    }
  }

  return 0;
}