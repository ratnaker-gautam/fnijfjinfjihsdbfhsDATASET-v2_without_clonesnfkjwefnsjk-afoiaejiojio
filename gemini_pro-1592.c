//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define a structure to represent a fitness activity
typedef struct {
  char *name;
  int duration;
  int intensity;
  time_t timestamp;
} Activity;

// Define a structure to represent a fitness tracker
typedef struct {
  char *username;
  int num_activities;
  Activity *activities;
} FitnessTracker;

// Create a new fitness tracker
FitnessTracker *create_fitness_tracker(char *username) {
  FitnessTracker *tracker = malloc(sizeof(FitnessTracker));
  tracker->username = username;
  tracker->num_activities = 0;
  tracker->activities = NULL;
  return tracker;
}

// Add an activity to a fitness tracker
void add_activity(FitnessTracker *tracker, Activity *activity) {
  tracker->num_activities++;
  tracker->activities = realloc(tracker->activities, sizeof(Activity) * tracker->num_activities);
  tracker->activities[tracker->num_activities - 1] = *activity;
}

// Print the activities in a fitness tracker
void print_activities(FitnessTracker *tracker) {
  for (int i = 0; i < tracker->num_activities; i++) {
    printf("Activity %d:\n", i + 1);
    printf("Name: %s\n", tracker->activities[i].name);
    printf("Duration: %d minutes\n", tracker->activities[i].duration);
    printf("Intensity: %d\n", tracker->activities[i].intensity);
    printf("Timestamp: %s\n", ctime(&tracker->activities[i].timestamp));
  }
}

// Free the memory allocated for a fitness tracker
void free_fitness_tracker(FitnessTracker *tracker) {
  for (int i = 0; i < tracker->num_activities; i++) {
    free(tracker->activities[i].name);
  }
  free(tracker->activities);
  free(tracker);
}

// Main function
int main() {
  // Create a fitness tracker for a user
  FitnessTracker *tracker = create_fitness_tracker("John Doe");

  // Add some activities to the tracker
  Activity activity1 = {"Running", 30, 7, time(NULL)};
  Activity activity2 = {"Cycling", 45, 8, time(NULL)};
  Activity activity3 = {"Swimming", 60, 9, time(NULL)};
  add_activity(tracker, &activity1);
  add_activity(tracker, &activity2);
  add_activity(tracker, &activity3);

  // Print the activities in the tracker
  printf("Activities for user %s:\n", tracker->username);
  print_activities(tracker);

  // Free the memory allocated for the tracker
  free_fitness_tracker(tracker);

  return 0;
}