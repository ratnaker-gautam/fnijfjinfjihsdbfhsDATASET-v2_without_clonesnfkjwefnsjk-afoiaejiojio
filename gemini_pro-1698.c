//GEMINI-pro DATASET v1.0 Category: Natural Language Date Converter ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

// Define the structure of the date
typedef struct {
    int day;
    int month;
    int year;
} Date;

// Define the structure of the thread arguments
typedef struct {
    Date *date;
    char *format;
} ThreadArgs;

// Define the function that will be executed by each thread
void *convert_date(void *args) {
    // Get the thread arguments
    ThreadArgs *threadArgs = (ThreadArgs *)args;

    // Convert the date to the specified format
    char *convertedDate = malloc(100);
    strftime(convertedDate, 100, threadArgs->format, threadArgs->date);

    // Print the converted date
    printf("%s\n", convertedDate);

    // Free the allocated memory
    free(convertedDate);

    // Return NULL to indicate that the thread has finished executing
    return NULL;
}

// Define the main function
int main() {
    // Create a date
    Date date = { 1, 1, 2000 };

    // Create an array of thread arguments
    ThreadArgs threadArgs[3];
    threadArgs[0].date = &date;
    threadArgs[0].format = "%d/%m/%Y";
    threadArgs[1].date = &date;
    threadArgs[1].format = "%m/%d/%Y";
    threadArgs[2].date = &date;
    threadArgs[2].format = "%Y-%m-%d";

    // Create an array of threads
    pthread_t threads[3];

    // Create the threads
    for (int i = 0; i < 3; i++) {
        pthread_create(&threads[i], NULL, convert_date, &threadArgs[i]);
    }

    // Join the threads
    for (int i = 0; i < 3; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}