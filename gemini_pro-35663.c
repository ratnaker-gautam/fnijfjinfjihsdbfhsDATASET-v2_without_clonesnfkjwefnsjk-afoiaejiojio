//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: shape shifting
#include <stdio.h>
#include <time.h>

int main() {
  // Initialize variables
  int steps = 0;
  int distance = 0;
  int calories = 0;
  int heartRate = 0;
  time_t start, end;

  // Start the timer
  time(&start);

  while (1) {
    // Simulate data collection
    steps++;
    distance++;
    calories++;
    heartRate++;

    // Display the data
    printf("Steps: %d\n", steps);
    printf("Distance: %d\n", distance);
    printf("Calories: %d\n", calories);
    printf("Heart Rate: %d\n", heartRate);

    // Sleep for 1 second
    sleep(1);

    // Check if 10 seconds have passed
    time(&end);
    if (difftime(end, start) >= 10) {
      // Reset the timer
      time(&start);

      // Print the data to a file
      FILE *fp = fopen("fitness.txt", "w");
      fprintf(fp, "Steps: %d\n", steps);
      fprintf(fp, "Distance: %d\n", distance);
      fprintf(fp, "Calories: %d\n", calories);
      fprintf(fp, "Heart Rate: %d\n", heartRate);
      fclose(fp);

      // Reset the data
      steps = 0;
      distance = 0;
      calories = 0;
      heartRate = 0;
    }
  }

  return 0;
}