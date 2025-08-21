//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct time_travel_event {
  time_t timestamp;
  char *description;
};

struct time_travel_log {
  int num_events;
  struct time_travel_event *events;
};

struct time_travel_machine {
  struct time_travel_log *log;
  time_t current_time;
};

struct time_travel_machine *create_time_travel_machine() {
  struct time_travel_machine *ttm = malloc(sizeof(struct time_travel_machine));
  ttm->log = malloc(sizeof(struct time_travel_log));
  ttm->log->num_events = 0;
  ttm->log->events = NULL;
  ttm->current_time = time(NULL);
  return ttm;
}

void destroy_time_travel_machine(struct time_travel_machine *ttm) {
  for (int i = 0; i < ttm->log->num_events; i++) {
    free(ttm->log->events[i].description);
  }
  free(ttm->log->events);
  free(ttm->log);
  free(ttm);
}

void time_travel_to(struct time_travel_machine *ttm, time_t timestamp) {
  ttm->current_time = timestamp;
  struct time_travel_event event;
  event.timestamp = timestamp;
  event.description = malloc(100);
  sprintf(event.description, "Time travel to %s", ctime(&timestamp));
  add_event_to_log(ttm->log, event);
}

void add_event_to_log(struct time_travel_log *log, struct time_travel_event event) {
  log->events = realloc(log->events, (log->num_events + 1) * sizeof(struct time_travel_event));
  log->events[log->num_events++] = event;
}

void print_time_travel_log(struct time_travel_log *log) {
  for (int i = 0; i < log->num_events; i++) {
    printf("%s: %s\n", ctime(&log->events[i].timestamp), log->events[i].description);
  }
}

int main() {
  struct time_travel_machine *ttm = create_time_travel_machine();

  time_travel_to(ttm, time(NULL) - 60 * 60 * 24);
  time_travel_to(ttm, time(NULL) + 60 * 60 * 24);

  print_time_travel_log(ttm->log);

  destroy_time_travel_machine(ttm);
  return 0;
}