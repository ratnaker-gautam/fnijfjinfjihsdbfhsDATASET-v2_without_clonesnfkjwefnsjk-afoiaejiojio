//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

#define MAX_EVENTS 100
#define MAX_EVENT_SIZE 1024

typedef struct {
  time_t timestamp;
  char data[MAX_EVENT_SIZE];
} event_t;

event_t events[MAX_EVENTS];
int num_events = 0;

void log_event(char *data) {
  if (num_events >= MAX_EVENTS) {
    printf("Event log is full, discarding oldest event.\n");
    memmove(events, events + 1, (MAX_EVENTS - 1) * sizeof(event_t));
    num_events--;
  }

  events[num_events].timestamp = time(NULL);
  strncpy(events[num_events].data, data, MAX_EVENT_SIZE - 1);
  events[num_events].data[MAX_EVENT_SIZE - 1] = '\0';
  num_events++;
}

void check_for_intrusion() {
  int i;

  for (i = 0; i < num_events; i++) {
    if (strstr(events[i].data, "root") != NULL) {
      printf("Intrusion detected: %s\n", events[i].data);
      exit(1);
    }
  }
}

int main(int argc, char **argv) {
  char *filename;
  FILE *file;
  char line[MAX_EVENT_SIZE];

  if (argc != 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    exit(1);
  }

  filename = argv[1];

  file = fopen(filename, "r");
  if (file == NULL) {
    perror("fopen");
    exit(1);
  }

  while (fgets(line, MAX_EVENT_SIZE, file) != NULL) {
    log_event(line);
  }

  fclose(file);

  check_for_intrusion();

  return 0;
}