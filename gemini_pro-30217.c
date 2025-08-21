//GEMINI-pro DATASET v1.0 Category: System event logger ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <syslog.h>
#include <pthread.h>

// Custom data structure for Romeo and Juliet messages
typedef struct {
    char *message;
    int priority;
} Message;

// Romeo and Juliet threads
pthread_t romeo_tid, juliet_tid;

// Mutex to protect access to shared data
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Buffer to store messages
char *buffer;

// Message queue
pthread_cond_t msg_queue = PTHREAD_COND_INITIALIZER;

// Romeo thread function
void *romeo(void *arg) {
    while (1) {
        // Lock the mutex
        pthread_mutex_lock(&mutex);

        // Romeo's message
        Message msg = { "O Romeo, Romeo! Wherefore art thou Romeo?", LOG_NOTICE };

        // Copy Romeo's message to the buffer
        buffer = malloc(strlen(msg.message) + 1);
        strcpy(buffer, msg.message);

        // Broadcast the message ready condition
        pthread_cond_broadcast(&msg_queue);

        // Unlock the mutex
        pthread_mutex_unlock(&mutex);

        // Sleep for a random amount of time
        struct timespec ts;
        ts.tv_sec = rand() % 5;
        ts.tv_nsec = (rand() % 1000) * 1000000;
        nanosleep(&ts, NULL);
    }

    return NULL;
}

// Juliet thread function
void *juliet(void *arg) {
    while (1) {
        // Lock the mutex
        pthread_mutex_lock(&mutex);

        // Wait for a message to be ready
        pthread_cond_wait(&msg_queue, &mutex);

        // Get the message
        Message msg = { buffer, LOG_NOTICE };

        // Log the message
        syslog(msg.priority, "%s", msg.message);

        // Juliet's response
        Message response = { "O Romeo, Romeo! wherefore art thou Romeo?", LOG_NOTICE };

        // Copy Juliet's response to the buffer
        buffer = malloc(strlen(response.message) + 1);
        strcpy(buffer, response.message);

        // Broadcast the message ready condition
        pthread_cond_broadcast(&msg_queue);

        // Unlock the mutex
        pthread_mutex_unlock(&mutex);

        // Sleep for a random amount of time
        struct timespec ts;
        ts.tv_sec = rand() % 5;
        ts.tv_nsec = (rand() % 1000) * 1000000;
        nanosleep(&ts, NULL);
    }

    return NULL;
}

int main() {
    // Initialize the syslog
    openlog("romeo_and_juliet", LOG_PID, LOG_USER);

    // Create the Romeo and Juliet threads
    pthread_create(&romeo_tid, NULL, romeo, NULL);
    pthread_create(&juliet_tid, NULL, juliet, NULL);

    // Join the Romeo and Juliet threads
    pthread_join(romeo_tid, NULL);
    pthread_join(juliet_tid, NULL);

    // Close the syslog
    closelog();

    return 0;
}