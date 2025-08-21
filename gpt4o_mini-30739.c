//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define LOG_FILE "event_log.txt"
#define MAX_EVENT_LENGTH 256
#define MAX_THREAD_COUNT 5

pthread_mutex_t log_mutex;
FILE *log_file;

void init_logger() {
    pthread_mutex_init(&log_mutex, NULL);
    log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        perror("Failed to open log file");
        exit(EXIT_FAILURE);
    }
}

void close_logger() {
    fclose(log_file);
    pthread_mutex_destroy(&log_mutex);
}

void log_event(const char *event) {
    pthread_mutex_lock(&log_mutex);
    fprintf(log_file, "%s\n", event);
    fflush(log_file);  // Ensure the log is written immediately
    pthread_mutex_unlock(&log_mutex);
}

const char* get_current_time() {
    static char buffer[20];
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", tm_info);
    return buffer;
}

void *event_generator(void *arg) {
    int thread_id = *((int *)arg);
    char event[MAX_EVENT_LENGTH];
    for (int i = 0; i < 10; ++i) {
        snprintf(event, sizeof(event), "Thread %d: Event %d occurred at %s", thread_id, i, get_current_time());
        log_event(event);
        sleep(rand() % 3);  // Sleep for a random time between 0 to 2 seconds
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    init_logger();

    pthread_t threads[MAX_THREAD_COUNT];
    int thread_ids[MAX_THREAD_COUNT];

    // Create threads to generate events
    for (int i = 0; i < MAX_THREAD_COUNT; ++i) {
        thread_ids[i] = i + 1;
        if (pthread_create(&threads[i], NULL, event_generator, &thread_ids[i]) != 0) {
            perror("Failed to create thread");
            close_logger();
            exit(EXIT_FAILURE);
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < MAX_THREAD_COUNT; ++i) {
        pthread_join(threads[i], NULL);
    }
    
    close_logger();
    printf("Event logging completed. Check %s for logged events.\n", LOG_FILE);
    return 0;
}