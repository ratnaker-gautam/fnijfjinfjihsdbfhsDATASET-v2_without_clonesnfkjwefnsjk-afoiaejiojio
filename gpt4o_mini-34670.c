//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <pthread.h>

#define LOG_FILE "event_log.txt"
#define MAX_EVENT_LEN 256
#define MAX_BUFFER_SIZE 1024

typedef struct {
    char event[MAX_EVENT_LEN];
    time_t timestamp;
} Event;

pthread_mutex_t log_mutex = PTHREAD_MUTEX_INITIALIZER;

void log_event(const char *event_description) {
    pthread_mutex_lock(&log_mutex);
    FILE *file = fopen(LOG_FILE, "a");
    if (!file) {
        perror("Failed to open log file");
        pthread_mutex_unlock(&log_mutex);
        return;
    }
    
    Event event;
    strncpy(event.event, event_description, MAX_EVENT_LEN);
    event.timestamp = time(NULL);
    
    fprintf(file, "[%ld] %s\n", event.timestamp, event.event);
    fclose(file);
    pthread_mutex_unlock(&log_mutex);
}

void *event_generator(void *arg) {
    int index = *(int *)arg;
    char event_desc[MAX_EVENT_LEN];
    
    for (int i = 0; i < 5; i++) {
        sprintf(event_desc, "Generated Event %d from Thread %d", i + 1, index);
        log_event(event_desc);
        sleep(1);
    }
    
    return NULL;
}

void display_events() {
    FILE *file = fopen(LOG_FILE, "r");
    if (!file) {
        perror("Failed to open log file for reading");
        return;
    }
    
    char buffer[MAX_BUFFER_SIZE];
    printf("\n=== Event Log ===\n");
    
    while (fgets(buffer, MAX_BUFFER_SIZE, file)) {
        printf("%s", buffer);
    }
    
    fclose(file);
}

int main() {
    pthread_t threads[3];
    int thread_ids[3];
    
    for (int i = 0; i < 3; i++) {
        thread_ids[i] = i + 1;
        if (pthread_create(&threads[i], NULL, event_generator, &thread_ids[i]) != 0) {
            perror("Failed to create thread");
            return EXIT_FAILURE;
        }
    }
    
    for (int i = 0; i < 3; i++) {
        pthread_join(threads[i], NULL);
    }
    
    display_events();
    
    return EXIT_SUCCESS;
}