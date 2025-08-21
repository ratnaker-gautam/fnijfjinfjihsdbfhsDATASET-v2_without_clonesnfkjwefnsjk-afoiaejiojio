//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EVENTS 100

struct Event {
  int year;
  char *description;
};

struct Event events[MAX_EVENTS];
int num_events = 0;

void add_event(int year, const char *description) {
  if (num_events == MAX_EVENTS) {
    fprintf(stderr, "Error: Too many events.\n");
    exit(1);
  }

  events[num_events].year = year;
  events[num_events].description = strdup(description);
  num_events++;
}

void print_events() {
  for (int i = 0; i < num_events; i++) {
    printf("%d: %s\n", events[i].year, events[i].description);
  }
}

void free_events() {
  for (int i = 0; i < num_events; i++) {
    free(events[i].description);
  }
}

int main() {
  add_event(1969, "Neil Armstrong walks on the moon.");
  add_event(1989, "The Berlin Wall falls.");
  add_event(2001, "The first iPod is released.");
  add_event(2008, "Barack Obama becomes the first African-American president of the United States.");
  add_event(2012, "Hurricane Sandy devastates New York City.");

  print_events();

  free_events();

  return 0;
}