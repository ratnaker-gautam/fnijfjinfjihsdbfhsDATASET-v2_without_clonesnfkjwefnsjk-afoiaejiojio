//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of steps that can be recorded
#define MAX_STEPS 10000

// Define the structure of a fitness tracker record
typedef struct {
    time_t timestamp;
    int steps;
    int distance;
    int calories;
} FitnessTrackerRecord;

// Define the array of fitness tracker records
FitnessTrackerRecord records[MAX_STEPS];

// Define the current index of the fitness tracker record array
int currentRecordIndex = 0;

// Get the current time
time_t getCurrentTime() {
    return time(NULL);
}

// Add a new fitness tracker record
void addFitnessTrackerRecord(int steps, int distance, int calories) {
    // Check if the array of fitness tracker records is full
    if (currentRecordIndex == MAX_STEPS) {
        printf("Error: The array of fitness tracker records is full.\n");
        return;
    }

    // Create a new fitness tracker record
    FitnessTrackerRecord record;
    record.timestamp = getCurrentTime();
    record.steps = steps;
    record.distance = distance;
    record.calories = calories;

    // Add the new fitness tracker record to the array
    records[currentRecordIndex] = record;

    // Increment the current index of the fitness tracker record array
    currentRecordIndex++;
}

// Print the fitness tracker records
void printFitnessTrackerRecords() {
    // Iterate over the array of fitness tracker records
    for (int i = 0; i < currentRecordIndex; i++) {
        // Get the fitness tracker record
        FitnessTrackerRecord record = records[i];

        // Print the fitness tracker record
        printf("Timestamp: %s", ctime(&record.timestamp));
        printf("Steps: %d\n", record.steps);
        printf("Distance: %d m\n", record.distance);
        printf("Calories: %d kcal\n", record.calories);
        printf("\n");
    }
}

// Main function
int main() {
    // Add some sample fitness tracker records
    addFitnessTrackerRecord(1000, 500, 200);
    addFitnessTrackerRecord(2000, 1000, 400);
    addFitnessTrackerRecord(3000, 1500, 600);

    // Print the fitness tracker records
    printFitnessTrackerRecords();

    return 0;
}