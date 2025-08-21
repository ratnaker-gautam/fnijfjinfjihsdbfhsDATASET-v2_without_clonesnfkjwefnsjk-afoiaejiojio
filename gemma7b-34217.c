//Gemma-7B DATASET v1.0 Category: Fitness Tracker ; Style: sophisticated
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_Readings 100

typedef struct {
  char name[20];
  int age;
  double height;
  double weight;
  int readings[MAX_Readings];
  int current_reading_index;
} FitnessTrackerData;

FitnessTrackerData fitness_tracker_data;

void initialize_fitness_tracker_data() {
  fitness_tracker_data.current_reading_index = 0;
  for (int i = 0; i < MAX_Readings; i++) {
    fitness_tracker_data.readings[i] = 0;
  }
}

void add_reading(int reading) {
  fitness_tracker_data.readings[fitness_tracker_data.current_reading_index] = reading;
  fitness_tracker_data.current_reading_index++;
}

void display_readings() {
  printf("Readings:\n");
  for (int i = 0; i < fitness_tracker_data.current_reading_index; i++) {
    printf("%d ", fitness_tracker_data.readings[i]);
  }
  printf("\n");
}

int main() {
  initialize_fitness_tracker_data();

  // Add some readings
  add_reading(80);
  add_reading(75);
  add_reading(82);
  add_reading(78);

  // Display the readings
  display_readings();

  return 0;
}