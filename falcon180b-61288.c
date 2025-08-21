//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_THREADS 10
#define BUFFER_SIZE 1024

// Mutex for critical section
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for threads to wait on
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Flag to indicate if data is available in the buffer
int data_available = 0;

// Buffer to store incoming data
char buffer[BUFFER_SIZE];

// Function to be executed by each thread
void *thread_function(void *arg) {
    int thread_id = *(int *) arg;
    char thread_buffer[BUFFER_SIZE];
    
    // Initialize the buffer for the thread
    memset(thread_buffer, 0, BUFFER_SIZE);
    
    // Loop until the thread is signaled to stop
    while (1) {
        // Lock the mutex before checking the condition variable
        pthread_mutex_lock(&lock);
        
        // Wait for data to become available in the buffer
        while (!data_available) {
            pthread_cond_wait(&cond, &lock);
        }
        
        // Copy the data from the shared buffer to the thread's buffer
        strcpy(thread_buffer, buffer);
        
        // Unlock the mutex
        pthread_mutex_unlock(&lock);
        
        // Process the data in the thread's buffer
        printf("Thread %d received data: %s\n", thread_id, thread_buffer);
        
        // Signal the main thread that the data has been processed
        pthread_mutex_lock(&lock);
        data_available = 0;
        pthread_cond_signal(&cond);
        pthread_mutex_unlock(&lock);
    }
    
    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    int thread_ids[MAX_THREADS];
    
    // Create the threads
    for (int i = 0; i < MAX_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, thread_function, (void *) &thread_ids[i]);
    }
    
    // Main loop to send data to the threads
    while (1) {
        // Lock the mutex before checking the condition variable
        pthread_mutex_lock(&lock);
        
        // Wait for all threads to finish processing the data
        while (data_available) {
            pthread_cond_wait(&cond, &lock);
        }
        
        // Signal the threads that new data is available
        strcpy(buffer, "New data available!");
        data_available = 1;
        
        // Unlock the mutex
        pthread_mutex_unlock(&lock);
        
        // Sleep for a short time before sending more data
        sleep(1);
    }
    
    return 0;
}