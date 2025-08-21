//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX_ACTIVITIES 100

struct Activity {
  char name[80];
  int duration;
  int intensity;
  time_t timestamp;
};

struct FitnessTracker {
  struct Activity activities[MAX_ACTIVITIES];
  int num_activities;
  char user[80];
  int age;
  int weight;
};

void create_fitness_tracker(struct FitnessTracker *tracker, char *user, int age, int weight) {
  strcpy(tracker->user, user);
  tracker->age = age;
  tracker->weight = weight;
  tracker->num_activities = 0;
}

void add_activity(struct FitnessTracker *tracker, struct Activity *activity) {
  if (tracker->num_activities < MAX_ACTIVITIES) {
    tracker->activities[tracker->num_activities++] = *activity;
  }
}

void print_fitness_tracker(struct FitnessTracker *tracker) {
  printf("User: %s\n", tracker->user);
  printf("Age: %d\n", tracker->age);
  printf("Weight: %d\n", tracker->weight);
  printf("\nActivities:\n");
  for (int i = 0; i < tracker->num_activities; i++) {
    printf("  %s (%d minutes, intensity %d)\n", tracker->activities[i].name, tracker->activities[i].duration, tracker->activities[i].intensity);
  }
}

int main() {
  struct FitnessTracker tracker;
  struct Activity activity;

  create_fitness_tracker(&tracker, "John Doe", 30, 180);

  strcpy(activity.name, "Running");
  activity.duration = 30;
  activity.intensity = 7;
  activity.timestamp = time(NULL);
  add_activity(&tracker, &activity);

  strcpy(activity.name, "Cycling");
  activity.duration = 45;
  activity.intensity = 8;
  activity.timestamp = time(NULL);
  add_activity(&tracker, &activity);

  strcpy(activity.name, "Swimming");
  activity.duration = 60;
  activity.intensity = 9;
  activity.timestamp = time(NULL);
  add_activity(&tracker, &activity);

  print_fitness_tracker(&tracker);

  return 0;
}