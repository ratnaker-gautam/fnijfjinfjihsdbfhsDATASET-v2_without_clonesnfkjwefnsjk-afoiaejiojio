//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10

// Mutex for critical section
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for synchronization
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Array to store thread IDs
pthread_t threads[MAX_THREADS];

// Function to read a line from the CSV file and print it
void* read_csv_line(void* arg) {
    FILE* fp = (FILE*) arg;
    char line[1024];

    // Lock the mutex before reading the line
    pthread_mutex_lock(&mutex);

    // Read a line from the file
    if (fgets(line, sizeof(line), fp) == NULL) {
        // End of file reached, unlock the mutex and return
        pthread_mutex_unlock(&mutex);
        return NULL;
    }

    // Print the line
    printf("%s", line);

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    // Notify other threads that a line has been read
    pthread_cond_signal(&cond);

    return NULL;
}

// Function to create a thread for reading the CSV file
void create_thread(FILE* fp) {
    int i;

    // Lock the mutex before creating a thread
    pthread_mutex_lock(&mutex);

    // Check if there are any available threads
    for (i = 0; i < MAX_THREADS; i++) {
        if (threads[i] == 0) {
            // Create a new thread and add it to the array
            threads[i] = pthread_create(&threads[i], NULL, read_csv_line, (void*) fp);
            break;
        }
    }

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);
}

// Main function
int main(int argc, char** argv) {
    FILE* fp;
    int i;

    // Open the CSV file
    fp = fopen("data.csv", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    // Create the initial thread for reading the file
    create_thread(fp);

    // Join all the threads
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Close the file
    fclose(fp);

    return 0;
}