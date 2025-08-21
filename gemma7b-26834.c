//Gemma-7B DATASET v1.0 Category: Fitness Tracker ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BUFFER_SIZE 256

typedef struct {
    int heart_rate;
    int steps_taken;
    char date[MAX_BUFFER_SIZE];
    char time[MAX_BUFFER_SIZE];
} FitnessTrackerData;

int main()
{
    FitnessTrackerData data;
    char input_buffer[MAX_BUFFER_SIZE];
    int input_length = 0;
    time_t timestamp;

    // Initialize the fitness tracker data
    data.heart_rate = 0;
    data.steps_taken = 0;
    strcpy(data.date, "");
    strcpy(data.time, "");

    // Get the current timestamp
    timestamp = time(NULL);
    strftime(data.date, MAX_BUFFER_SIZE, "%Y-%m-%d", localtime(&timestamp));
    strftime(data.time, MAX_BUFFER_SIZE, "%H:%M:%S", localtime(&timestamp));

    // Enter the heart rate and number of steps taken
    printf("Enter your heart rate:");
    fgets(input_buffer, MAX_BUFFER_SIZE, stdin);
    input_length = strlen(input_buffer);
    if (input_length > 0) {
        data.heart_rate = atoi(input_buffer);
    }

    printf("Enter the number of steps taken:");
    fgets(input_buffer, MAX_BUFFER_SIZE, stdin);
    input_length = strlen(input_buffer);
    if (input_length > 0) {
        data.steps_taken = atoi(input_buffer);
    }

    // Display the fitness tracker data
    printf("Your fitness tracker data:");
    printf("\nHeart rate: %d", data.heart_rate);
    printf("\nSteps taken: %d", data.steps_taken);
    printf("\nDate: %s", data.date);
    printf("\nTime: %s", data.time);

    return 0;
}