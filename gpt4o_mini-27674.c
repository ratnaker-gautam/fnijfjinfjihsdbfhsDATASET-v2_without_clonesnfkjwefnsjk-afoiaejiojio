//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define LOG_FILE "event_log.txt"
#define MAX_EVENT_LENGTH 256
#define TIME_BUFFER_SIZE 30
#define MAX_HISTORY 100

typedef struct {
    char events[MAX_HISTORY][MAX_EVENT_LENGTH];
    int count;
} EventHistory;

EventHistory event_history = { .count = 0 };
pthread_mutex_t lock;

void get_current_time(char *buffer, size_t size) {
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(buffer, size, "%Y-%m-%d %H:%M:%S", tm_info);
}

void log_event(const char *event) {
    pthread_mutex_lock(&lock);
    
    if (event_history.count < MAX_HISTORY) {
        strncpy(event_history.events[event_history.count], event, MAX_EVENT_LENGTH);
        event_history.count++;
    } else {
        fprintf(stderr, "Event history is full!\n");
    }
    
    pthread_mutex_unlock(&lock);
}

void write_to_file() {
    FILE *file = fopen(LOG_FILE, "a");
    if (!file) {
        perror("Failed to open log file");
        return;
    }

    pthread_mutex_lock(&lock);

    char time_buffer[TIME_BUFFER_SIZE];
    for (int i = 0; i < event_history.count; i++) {
        get_current_time(time_buffer, sizeof(time_buffer));
        fprintf(file, "[%s] %s\n", time_buffer, event_history.events[i]);
    }

    fclose(file);
    event_history.count = 0; // Reset history after writing
    pthread_mutex_unlock(&lock);
}

void *event_producer(void *arg) {
    const char *events[] = {
        "Started process A",
        "Started process B",
        "Completed process A",
        "Error while processing B",
        "Started cleanup",
        "Database connection established",
        "User logged in",
        "User logged out",
        "System update initiated",
        "System update completed",
        "Unexpected shutdown detected",
        "Monitoring services started"
    };

    while (1) {
        int index = rand() % (sizeof(events) / sizeof(events[0]));
        log_event(events[index]);
        sleep(1 + rand() % 3); // Sleep between 1 to 3 seconds
    }
    return NULL;
}

void *event_writer(void *arg) {
    while (1) {
        write_to_file();
        sleep(5); // Write the events every 5 seconds
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_mutex_init(&lock, NULL);

    pthread_t producer_thread, writer_thread;

    pthread_create(&producer_thread, NULL, event_producer, NULL);
    pthread_create(&writer_thread, NULL, event_writer, NULL);

    pthread_join(producer_thread, NULL);
    pthread_join(writer_thread, NULL);

    pthread_mutex_destroy(&lock);
    return 0;
}