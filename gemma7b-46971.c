//Gemma-7B DATASET v1.0 Category: System event logger ; Style: thoughtful
#include <stdio.h>
#include <time.h>
#include <stdlib.h>

#define LOG_MAX_SIZE 1024
#define LOG_FILE "event.log"

typedef struct EventLog {
  char data[LOG_MAX_SIZE];
  int size;
  time_t timestamp;
} EventLog;

EventLog* log_create() {
  EventLog* log = malloc(sizeof(EventLog));
  log->size = 0;
  log->timestamp = time(NULL);
  return log;
}

void log_add(EventLog* log, char* message) {
  if (log->size >= LOG_MAX_SIZE) {
    log_flush(log);
  }
  sprintf(log->data + log->size, "%s, %s\n", message, time(NULL) - log->timestamp);
  log->size += strlen(message) + 2;
}

void log_flush(EventLog* log) {
  FILE* file = fopen(LOG_FILE, "a");
  fprintf(file, "%s\n", log->data);
  fclose(file);
  log->size = 0;
  log->timestamp = time(NULL);
}

int main() {
  EventLog* log = log_create();
  log_add(log, "User logged in");
  log_add(log, "User purchased item");
  log_add(log, "User clicked on advertisement");
  log_flush(log);

  FILE* file = fopen(LOG_FILE, "r");
  char line[LOG_MAX_SIZE];
  while (fgets(line, LOG_MAX_SIZE, file) != NULL) {
    printf("%s\n", line);
  }
  fclose(file);

  return 0;
}