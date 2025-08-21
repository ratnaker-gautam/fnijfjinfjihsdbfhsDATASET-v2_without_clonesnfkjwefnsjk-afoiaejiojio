//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: complex
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STR_LEN 1024

typedef struct {
  char name[MAX_STR_LEN];
  time_t start_time;
  time_t end_time;
  uint32_t distance;
  uint32_t steps;
  uint32_t calories;
  uint32_t heart_rate;
} activity_t;

typedef struct {
  size_t num_activities;
  activity_t activities[100];
} fitness_tracker_t;

fitness_tracker_t fitness_tracker;

void init_fitness_tracker() {
  fitness_tracker.num_activities = 0;
}

void add_activity(char *name, time_t start_time, time_t end_time,
                   uint32_t distance, uint32_t steps, uint32_t calories,
                   uint32_t heart_rate) {
  if (fitness_tracker.num_activities < 100) {
    strcpy(fitness_tracker.activities[fitness_tracker.num_activities].name,
            name);
    fitness_tracker.activities[fitness_tracker.num_activities].start_time =
        start_time;
    fitness_tracker.activities[fitness_tracker.num_activities].end_time =
        end_time;
    fitness_tracker.activities[fitness_tracker.num_activities].distance =
        distance;
    fitness_tracker.activities[fitness_tracker.num_activities].steps = steps;
    fitness_tracker.activities[fitness_tracker.num_activities].calories =
        calories;
    fitness_tracker.activities[fitness_tracker.num_activities].heart_rate =
        heart_rate;
    fitness_tracker.num_activities++;
  }
}

void print_activities() {
  for (size_t i = 0; i < fitness_tracker.num_activities; i++) {
    printf("Activity: %s\n",
           fitness_tracker.activities[i].name);
    printf("Start time: %s\n",
           ctime(&fitness_tracker.activities[i].start_time));
    printf("End time: %s\n",
           ctime(&fitness_tracker.activities[i].end_time));
    printf("Distance: %u meters\n",
           fitness_tracker.activities[i].distance);
    printf("Steps: %u\n", fitness_tracker.activities[i].steps);
    printf("Calories: %u kcal\n",
           fitness_tracker.activities[i].calories);
    printf("Heart rate: %u bpm\n",
           fitness_tracker.activities[i].heart_rate);
    printf("\n");
  }
}

int main() {
  init_fitness_tracker();

  add_activity("Running", time(NULL), time(NULL) + 600, 1000, 2000,
               500, 120);
  add_activity("Cycling", time(NULL) + 3600, time(NULL) + 4200, 1500, 1000,
               300, 100);
  add_activity("Swimming", time(NULL) + 7200, time(NULL) + 8400, 500, 1500,
               200, 90);

  print_activities();

  return 0;
}