//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_EVENTS 100
#define LOG_FILE "event_log.txt"

typedef struct {
    int event_id;
    char message[256];
} Event;

Event eventQueue[MAX_EVENTS];
int eventCount = 0;
pthread_mutex_t mutex;

void log_event(Event event) {
    pthread_mutex_lock(&mutex);
    
    // Open log file and append the event
    FILE *logfile = fopen(LOG_FILE, "a");
    if (logfile == NULL) {
        perror("Failed to open log file");
        pthread_mutex_unlock(&mutex);
        return;
    }
    
    // Write the timestamp and log message
    time_t now = time(NULL);
    fprintf(logfile, "[%s] Event ID: %d - %s\n", ctime(&now), event.event_id, event.message);
    
    fclose(logfile);
    pthread_mutex_unlock(&mutex);
}

void *event_generator(void *arg) {
    for (int i = 0; i < 10; ++i) {
        Event event;
        event.event_id = eventCount++;
        snprintf(event.message, sizeof(event.message), "Generated event number %d", event.event_id);
        log_event(event);
        sleep(1); // Sleep for a while to simulate time between events
    }
    return NULL;
}

void *event_listener(void *arg) {
    for (int i = 0; i < 10; ++i) {
        Event event;
        event.event_id = i;
        snprintf(event.message, sizeof(event.message), "Processed event number %d", event.event_id);
        log_event(event);
        sleep(2); // Sleep for a while to simulate processing time
    }
    return NULL;
}

int main() {
    pthread_t generator_thread, listener_thread;

    // Initialize mutex
    if (pthread_mutex_init(&mutex, NULL) != 0) {
        printf("Mutex initialization failed\n");
        return 1;
    }

    // Create the generator and listener threads
    pthread_create(&generator_thread, NULL, event_generator, NULL);
    pthread_create(&listener_thread, NULL, event_listener, NULL);

    // Wait for both threads to finish
    pthread_join(generator_thread, NULL);
    pthread_join(listener_thread, NULL);

    // Destroy mutex
    pthread_mutex_destroy(&mutex);
    
    printf("Event logging completed. Check the log file: %s\n", LOG_FILE);
    return 0;
}