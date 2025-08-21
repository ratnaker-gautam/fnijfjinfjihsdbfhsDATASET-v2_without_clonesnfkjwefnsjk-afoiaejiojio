//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include <unistd.h>

#define LOG_FILE "event_log.txt"
#define MAX_LOG_SIZE 256
#define NUM_THREADS 5

// Struct to hold log event data
typedef struct {
    char message[MAX_LOG_SIZE];
} log_event_t;

// Function prototypes
void log_event(const char *message);
void *generate_events(void *arg);
void get_timestamp(char *buffer, size_t size);

int main() {
    pthread_t threads[NUM_THREADS];
    int i;

    // Clear the log file at the start
    FILE *file = fopen(LOG_FILE, "w");
    if (file) {
        fclose(file);
    } else {
        perror("Error opening log file");
        return EXIT_FAILURE;
    }

    // Create multiple threads to simulate event logging
    for (i = 0; i < NUM_THREADS; i++) {
        if (pthread_create(&threads[i], NULL, generate_events, NULL) != 0) {
            perror("Failed to create thread");
            return EXIT_FAILURE;
        }
    }

    // Wait for all threads to finish
    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Event logging completed. Check the log file: %s\n", LOG_FILE);
    return EXIT_SUCCESS;
}

// Function to log an event to the file
void log_event(const char *message) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file) {
        char timestamp[20];
        get_timestamp(timestamp, sizeof(timestamp));
        fprintf(file, "[%s] %s\n", timestamp, message);
        fclose(file);
    } else {
        perror("Error opening log file");
    }
}

// Function to generate mock log events
void *generate_events(void *arg) {
    char log_messages[][MAX_LOG_SIZE] = {
        "User login successful",
        "File upload completed",
        "Error: Unable to connect to database",
        "User logout",
        "File deleted",
        "Settings updated",
        "New user registration",
        "Password changed",
        "Payment processed successfully",
        "Session expired"
    };
    
    int log_messages_count = sizeof(log_messages) / sizeof(log_messages[0]);
    for (int i = 0; i < 10; i++) {
        int msg_index = rand() % log_messages_count;
        log_event(log_messages[msg_index]);
        sleep(rand() % 2); // Sleep for a random interval
    }
    return NULL;
}

// Function to get the current timestamp
void get_timestamp(char *buffer, size_t size) {
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(buffer, size, "%Y-%m-%d %H:%M:%S", tm_info);
}