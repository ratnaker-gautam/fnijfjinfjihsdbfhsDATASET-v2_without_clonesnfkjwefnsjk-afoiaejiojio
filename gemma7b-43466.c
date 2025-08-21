//Gemma-7B DATASET v1.0 Category: Fitness Tracker ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BUFFER_SIZE 1024

typedef struct FitTrackerData {
    int heartRate;
    double distanceTraveled;
    int stepsTaken;
    char timestamp[MAX_BUFFER_SIZE];
} FitTrackerData;

int main() {
    FitTrackerData data;
    char inputBuffer[MAX_BUFFER_SIZE];
    int inputLength;
    time_t timestamp;

    // Initialize the data structure
    data.heartRate = 0;
    data.distanceTraveled = 0.0;
    data.stepsTaken = 0;

    // Get the current timestamp
    timestamp = time(NULL);
    strftime(data.timestamp, MAX_BUFFER_SIZE, "%Y-%m-%d %H:%M:%S", localtime(&timestamp));

    // Start the loop to collect data
    while (1) {
        // Get the user input
        printf("Enter your heart rate: ");
        fgets(inputBuffer, MAX_BUFFER_SIZE, stdin);
        inputLength = strlen(inputBuffer);

        // Check if the input is valid
        if (inputLength > 0 && inputBuffer[0] >= '0' && inputBuffer[0] <= '9') {
            // Convert the input to an integer
            data.heartRate = atoi(inputBuffer);
        } else {
            // Invalid input, prompt the user to try again
            printf("Invalid input. Please try again.\n");
            continue;
        }

        // Get the user input for distance traveled
        printf("Enter the distance traveled (in miles): ");
        fgets(inputBuffer, MAX_BUFFER_SIZE, stdin);
        inputLength = strlen(inputBuffer);

        // Check if the input is valid
        if (inputLength > 0 && inputBuffer[0] >= '0' && inputBuffer[0] <= '9') {
            // Convert the input to a double
            data.distanceTraveled = atof(inputBuffer);
        } else {
            // Invalid input, prompt the user to try again
            printf("Invalid input. Please try again.\n");
            continue;
        }

        // Get the user input for steps taken
        printf("Enter the number of steps taken: ");
        fgets(inputBuffer, MAX_BUFFER_SIZE, stdin);
        inputLength = strlen(inputBuffer);

        // Check if the input is valid
        if (inputLength > 0 && inputBuffer[0] >= '0' && inputBuffer[0] <= '9') {
            // Convert the input to an integer
            data.stepsTaken = atoi(inputBuffer);
        } else {
            // Invalid input, prompt the user to try again
            printf("Invalid input. Please try again.\n");
            continue;
        }

        // Update the data structure
        data.heartRate = data.heartRate;
        data.distanceTraveled = data.distanceTraveled;
        data.stepsTaken = data.stepsTaken;

        // Print the data
        printf("**Fit Tracker Data:**\n");
        printf("Heart Rate: %d\n", data.heartRate);
        printf("Distance Traveled: %.2f miles\n", data.distanceTraveled);
        printf("Steps Taken: %d\n", data.stepsTaken);
        printf("Timestamp: %s\n", data.timestamp);

        // Pause the program
        pause();
    }

    return 0;
}