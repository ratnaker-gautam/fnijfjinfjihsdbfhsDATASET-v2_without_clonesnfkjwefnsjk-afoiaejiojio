//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_YEAR 2200
#define MIN_YEAR 1900
#define MAX_EVENTS 10

typedef struct {
  int year;
  char *description;
} Event;

Event events[MAX_EVENTS];
int num_events = 0;

void add_event(int year, char *description) {
  if (num_events >= MAX_EVENTS) {
    printf("Error: too many events\n");
    return;
  }
  events[num_events].year = year;
  events[num_events].description = description;
  num_events++;
}

void print_events() {
  for (int i = 0; i < num_events; i++) {
    printf("%d: %s\n", events[i].year, events[i].description);
  }
}

int main() {
  srand(time(NULL));
  int current_year = 2023;
  char input[100];
  while (1) {
    printf("Current year: %d\n", current_year);
    printf("Enter a year to travel to (or 'q' to quit): ");
    fgets(input, sizeof(input), stdin);
    if (strcmp(input, "q\n") == 0) {
      break;
    }
    int year = atoi(input);
    if (year < MIN_YEAR || year > MAX_YEAR) {
      printf("Error: invalid year\n");
      continue;
    }
    current_year = year;
    int num_new_events = rand() % 5 + 1;
    for (int i = 0; i < num_new_events; i++) {
      int event_year = current_year + rand() % 20;
      char description[50];
      sprintf(description, "Event %d", i + 1);
      add_event(event_year, description);
    }
    print_events();
  }
  return 0;
}