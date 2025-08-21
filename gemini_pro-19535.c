//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the colors for the fitness tracker
#define COLOR_RED "\033[31m"
#define COLOR_GREEN "\033[32m"
#define COLOR_YELLOW "\033[33m"
#define COLOR_BLUE "\033[34m"
#define COLOR_MAGENTA "\033[35m"
#define COLOR_CYAN "\033[36m"
#define COLOR_WHITE "\033[37m"
#define COLOR_RESET "\033[0m"

// Define the fitness tracker data
int steps = 0;
int calories = 0;
int distance = 0;

// Define the fitness tracker functions
void update_steps(int new_steps) {
  steps += new_steps;
}

void update_calories(int new_calories) {
  calories += new_calories;
}

void update_distance(int new_distance) {
  distance += new_distance;
}

void display_fitness_tracker() {
  // Clear the screen
  system("clear");

  // Display the fitness tracker data
  printf(COLOR_GREEN "Fitness Tracker" COLOR_RESET "\n");
  printf("Steps: %d\n", steps);
  printf("Calories: %d\n", calories);
  printf("Distance: %d meters\n", distance);
}

// Get the current time in seconds
int get_current_time() {
  time_t t = time(NULL);
  return (int)t;
}

// Main function
int main() {
  // Initialize the fitness tracker
  srand(time(NULL));
  update_steps(rand() % 100);
  update_calories(rand() % 100);
  update_distance(rand() % 100);

  // Display the fitness tracker
  display_fitness_tracker();

  // Start the fitness tracker loop
  while (1) {
    // Get the current time
    int current_time = get_current_time();

    // Update the fitness tracker data every second
    if (current_time % 1 == 0) {
      update_steps(rand() % 10);
      update_calories(rand() % 10);
      update_distance(rand() % 10);

      // Display the fitness tracker
      display_fitness_tracker();
    }
  }

  return 0;
}