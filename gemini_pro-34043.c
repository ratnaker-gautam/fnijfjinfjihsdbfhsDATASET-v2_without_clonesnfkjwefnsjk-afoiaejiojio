//GEMINI-pro DATASET v1.0 Category: Benchmarking ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000000

// Custom type to store time measurements
typedef struct TimeMeasurement {
    clock_t start;
    clock_t stop;
} TimeMeasurement;

// Function to initialize a TimeMeasurement struct
void initTimeMeasurement(TimeMeasurement *tm) {
    tm->start = tm->stop = 0;
}

// Function to start a time measurement
void startTimeMeasurement(TimeMeasurement *tm) {
    tm->start = clock();
}

// Function to stop a time measurement
void stopTimeMeasurement(TimeMeasurement *tm) {
    tm->stop = clock();
}

// Function to calculate the elapsed time of a TimeMeasurement in milliseconds
double calculateElapsedTime(TimeMeasurement tm) {
    return (double)(tm.stop - tm.start) / CLOCKS_PER_SEC * 1000;
}

int main() {
    // Initialize array with random numbers
    int array[ARRAY_SIZE];
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand();
    }

    // Initialize time measurements
    TimeMeasurement sortTime;
    initTimeMeasurement(&sortTime);

    // Start time measurement for sorting
    startTimeMeasurement(&sortTime);

    // Sort the array using bubble sort
    int tmp;
    for (int i = 0; i < ARRAY_SIZE - 1; i++) {
        for (int j = i + 1; j < ARRAY_SIZE; j++) {
            if (array[i] > array[j]) {
                tmp = array[i];
                array[i] = array[j];
                array[j] = tmp;
            }
        }
    }

    // Stop time measurement for sorting
    stopTimeMeasurement(&sortTime);

    // Print the elapsed time for sorting
    double elapsedTime = calculateElapsedTime(sortTime);
    printf("Sorting time: %.3f ms\n", elapsedTime);

    return 0;
}