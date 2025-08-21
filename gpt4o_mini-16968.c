//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <pthread.h>

#define LOG_FILE "event.log"
#define MAX_MSG_LENGTH 256
#define MAX_EVENTS 100

typedef struct {
    char message[MAX_MSG_LENGTH];
    time_t timestamp;
} LogEvent;

// Array to hold log events
LogEvent eventLog[MAX_EVENTS];
int eventCount = 0;

pthread_mutex_t logMutex;

void initLogger() {
    pthread_mutex_init(&logMutex, NULL);
}

void cleanupLogger() {
    pthread_mutex_destroy(&logMutex);
}

void logEvent(const char *message) {
    pthread_mutex_lock(&logMutex);
    if (eventCount < MAX_EVENTS) {
        strncpy(eventLog[eventCount].message, message, MAX_MSG_LENGTH);
        eventLog[eventCount].timestamp = time(NULL);
        eventCount++;
        
        // Write to file
        FILE *file = fopen(LOG_FILE, "a");
        if (file != NULL) {
            fprintf(file, "[%ld] %s\n", eventLog[eventCount - 1].timestamp, eventLog[eventCount - 1].message);
            fclose(file);
        }
    } else {
        printf("Event log is full!\n");
    }
    pthread_mutex_unlock(&logMutex);
}

void printLog() {
    pthread_mutex_lock(&logMutex);
    for (int i = 0; i < eventCount; i++) {
        printf("[%ld] %s\n", eventLog[i].timestamp, eventLog[i].message);
    }
    pthread_mutex_unlock(&logMutex);
}

void *eventGenerator(void *arg) {
    const char *messages[] = {
        "System booted successfully.",
        "User login: User1.",
        "User logout: User1.",
        "Disk space low warning.",
        "Network connection established.",
        "Configuration file loaded.",
        "Error: Disk read failure.",
        "User login: User2.",
        "User cancelled operation.",
        "Scheduled task executed."
    };
    int messageCount = sizeof(messages) / sizeof(messages[0]);

    for (int i = 0; i < 10; i++) {
        logEvent(messages[rand() % messageCount]);
        sleep(1); // Simulate time between events
    }

    return NULL;
}

int main() {
    srand(time(NULL));
    initLogger();

    pthread_t eventThread;
    if (pthread_create(&eventThread, NULL, eventGenerator, NULL) != 0) {
        fprintf(stderr, "Error creating thread\n");
        cleanupLogger();
        return 1;
    }

    // Simulate main program running and log events
    sleep(12); // Wait for events to be logged

    // Print all log events
    printf("Event Log:\n");
    printLog();

    pthread_join(eventThread, NULL);
    cleanupLogger();
    return 0;
}