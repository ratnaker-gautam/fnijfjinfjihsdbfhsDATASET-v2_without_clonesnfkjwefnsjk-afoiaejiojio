//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the maximum number of steps and heart rate records
#define MAX_STEPS 1000
#define MAX_HEART_RATE 100

// Define the structure of a step record
typedef struct {
    time_t timestamp;
    int steps;
} StepRecord;

// Define the structure of a heart rate record
typedef struct {
    time_t timestamp;
    int heart_rate;
} HeartRateRecord;

// Create an array of step records and an array of heart rate records
StepRecord step_records[MAX_STEPS];
HeartRateRecord heart_rate_records[MAX_HEART_RATE];

// Initialize the current number of steps and heart rate records to 0
int num_steps = 0;
int num_heart_rate_records = 0;

// Get the current time
time_t get_current_time() {
    return time(NULL);
}

// Add a new step record to the array
void add_step_record(int steps) {
    // Check if the array is full
    if (num_steps == MAX_STEPS) {
        printf("Error: Step record array is full!\n");
        return;
    }

    // Create a new step record
    StepRecord step_record;
    step_record.timestamp = get_current_time();
    step_record.steps = steps;

    // Add the new step record to the array
    step_records[num_steps++] = step_record;
}

// Add a new heart rate record to the array
void add_heart_rate_record(int heart_rate) {
    // Check if the array is full
    if (num_heart_rate_records == MAX_HEART_RATE) {
        printf("Error: Heart rate record array is full!\n");
        return;
    }

    // Create a new heart rate record
    HeartRateRecord heart_rate_record;
    heart_rate_record.timestamp = get_current_time();
    heart_rate_record.heart_rate = heart_rate;

    // Add the new heart rate record to the array
    heart_rate_records[num_heart_rate_records++] = heart_rate_record;
}

// Print the step records
void print_step_records() {
    printf("Step Records:\n");
    for (int i = 0; i < num_steps; i++) {
        printf("%ld, %d\n", step_records[i].timestamp, step_records[i].steps);
    }
}

// Print the heart rate records
void print_heart_rate_records() {
    printf("Heart Rate Records:\n");
    for (int i = 0; i < num_heart_rate_records; i++) {
        printf("%ld, %d\n", heart_rate_records[i].timestamp, heart_rate_records[i].heart_rate);
    }
}

// Main function
int main() {
    // Add some sample step records
    add_step_record(100);
    add_step_record(200);
    add_step_record(300);

    // Add some sample heart rate records
    add_heart_rate_record(70);
    add_heart_rate_record(80);
    add_heart_rate_record(90);

    // Print the step records
    print_step_records();

    // Print the heart rate records
    print_heart_rate_records();

    return 0;
}