//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include <unistd.h>

#define LOG_FILE "event_log.txt"
#define BUFFER_SIZE 256
#define MAX_EVENTS 100

typedef struct {
    char event_description[BUFFER_SIZE];
    time_t timestamp;
} Event;

typedef struct {
    Event events[MAX_EVENTS];
    int event_count;
    pthread_mutex_t lock;
} EventLogger;

EventLogger logger;

void initialize_logger() {
    logger.event_count = 0;
    pthread_mutex_init(&logger.lock, NULL);
}

void log_event(const char *description) {
    pthread_mutex_lock(&logger.lock);

    if (logger.event_count < MAX_EVENTS) {
        strncpy(logger.events[logger.event_count].event_description, description, BUFFER_SIZE);
        logger.events[logger.event_count].timestamp = time(NULL);
        logger.event_count++;
    } else {
        printf("Event log is full!\n");
    }

    pthread_mutex_unlock(&logger.lock);
}

void write_log_to_file() {
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        perror("Error opening log file");
        return;
    }

    pthread_mutex_lock(&logger.lock);
    
    for (int i = 0; i < logger.event_count; i++) {
        fprintf(file, "[%s] %s\n", ctime(&logger.events[i].timestamp), logger.events[i].event_description);
    }
    
    pthread_mutex_unlock(&logger.lock);
    
    fclose(file);
    logger.event_count = 0; // Reset the count after writing to the file
}

void *event_generator(void *arg) {
    char *events[] = {
        "User logged in",
        "User performed action A",
        "User logged out",
        "System error occurred",
        "User performed action B",
        "System started",
        "Back up completed",
        "User settings updated"
    };
    
    while (1) {
        int random_index = rand() % (sizeof(events) / sizeof(events[0]));
        log_event(events[random_index]);
        sleep(1); // Simulate time delay between events
    }
    
    return NULL;
}

void *log_writer(void *arg) {
    while (1) {
        sleep(5); // Write to log every 5 seconds
        write_log_to_file();
    }
    
    return NULL;
}

int main() {
    initialize_logger();

    srand(time(NULL));
    
    pthread_t generator_thread, writer_thread;

    // Create thread to generate events
    pthread_create(&generator_thread, NULL, event_generator, NULL);

    // Create thread to write logs to file
    pthread_create(&writer_thread, NULL, log_writer, NULL);

    // Wait for threads to finish (they won't in this example)
    pthread_join(generator_thread, NULL);
    pthread_join(writer_thread, NULL);

    // Clean up
    pthread_mutex_destroy(&logger.lock);
    return 0;
}