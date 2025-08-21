//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <pthread.h>

#define LOG_FILE "event_log.txt"
#define MAX_LOG_SIZE 256
#define MAX_EVENTS 100

typedef enum {
    INFO,
    WARNING,
    ERROR
} LogLevel;

const char *LogLevelNames[] = {
    "INFO",
    "WARNING",
    "ERROR"
};

typedef struct {
    LogLevel level;
    char message[MAX_LOG_SIZE];
    time_t timestamp;
} LogEvent;

LogEvent eventLog[MAX_EVENTS];
int logIndex = 0;
pthread_mutex_t logMutex;

void log_event(LogLevel level, const char *message) {
    // Lock the mutex to ensure thread safety
    pthread_mutex_lock(&logMutex);

    if (logIndex < MAX_EVENTS) {
        eventLog[logIndex].level = level;
        strncpy(eventLog[logIndex].message, message, MAX_LOG_SIZE);
        eventLog[logIndex].timestamp = time(NULL);
        logIndex++;
    } else {
        printf("Log event limit reached. Cannot log more events.\n");
    }

    pthread_mutex_unlock(&logMutex);
}

void flush_log_to_file() {
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        perror("Error opening log file");
        return;
    }

    for (int i = 0; i < logIndex; i++) {
        char buffer[30];
        struct tm *tm_info = localtime(&eventLog[i].timestamp);
        strftime(buffer, 30, "%Y-%m-%d %H:%M:%S", tm_info);
        fprintf(file, "[%s] [%s] %s\n", buffer, LogLevelNames[eventLog[i].level], eventLog[i].message);
    }

    fclose(file);
    logIndex = 0; // Reset log index after flushing
}

void *simulate_events(void *arg) {
    char message[MAX_LOG_SIZE];
    for (int i = 0; i < 10; i++) {
        snprintf(message, MAX_LOG_SIZE, "Simulated event %d", i + 1);

        if (i % 3 == 0) {
            log_event(INFO, message);
        } else if (i % 3 == 1) {
            log_event(WARNING, message);
        } else {
            log_event(ERROR, message);
        }

        sleep(1); // simulate some time delay between events
    }
    pthread_exit(NULL);
}

int main() {
    // Initialize the mutex
    if (pthread_mutex_init(&logMutex, NULL) != 0) {
        perror("Mutex initialization failed");
        return 1;
    }

    pthread_t thread1, thread2;

    // Create threads to simulate asynchronous event logging
    pthread_create(&thread1, NULL, simulate_events, NULL);
    pthread_create(&thread2, NULL, simulate_events, NULL);

    // Wait for threads to finish
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    // Flush any remaining log events to file
    flush_log_to_file();

    // Clean up the mutex
    pthread_mutex_destroy(&logMutex);

    printf("Event logging completed. Check '%s' for logged events.\n", LOG_FILE);
    return 0;
}