//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define MAX_NAME_LENGTH 20

typedef struct {
  char name[MAX_NAME_LENGTH];
  int year;
  int month;
  int day;
} Event;

Event events[MAX_EVENTS];
int num_events = 0;

void add_event(char *name, int year, int month, int day) {
  if (num_events == MAX_EVENTS) {
    printf("Error: Too many events.\n");
    return;
  }

  strcpy(events[num_events].name, name);
  events[num_events].year = year;
  events[num_events].month = month;
  events[num_events].day = day;

  num_events++;
}

void print_events() {
  for (int i = 0; i < num_events; i++) {
    printf("%s: %d-%d-%d\n", events[i].name, events[i].year, events[i].month, events[i].day);
  }
}

void travel_to_event(char *name) {
  for (int i = 0; i < num_events; i++) {
    if (strcmp(events[i].name, name) == 0) {
      time_t now = time(NULL);
      struct tm *tm = localtime(&now);

      tm->tm_year = events[i].year - 1900;
      tm->tm_mon = events[i].month - 1;
      tm->tm_mday = events[i].day;

      now = mktime(tm);

      printf("Time travel successful!\n");
      printf("Current date: %s", ctime(&now));

      return;
    }
  }

  printf("Error: Event not found.\n");
}

int main() {
  // Add some events
  add_event("Birth of Albert Einstein", 1879, 3, 14);
  add_event("Wright brothers' first flight", 1903, 12, 17);
  add_event("Assassination of Archduke Franz Ferdinand", 1914, 6, 28);
  add_event("End of World War II", 1945, 8, 15);
  add_event("First moon landing", 1969, 7, 20);

  // Print the events
  print_events();

  // Travel to an event
  travel_to_event("Assassination of Archduke Franz Ferdinand");

  return 0;
}