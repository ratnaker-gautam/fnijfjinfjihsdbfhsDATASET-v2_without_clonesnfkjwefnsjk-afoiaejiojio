//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_LOG_LINE 256
#define MAX_LOG_LEVEL 3
#define LOG_BUFFER_SIZE 1000

typedef struct {
    char *level;
    int count;
} LogLevelCount;

LogLevelCount logCounts[MAX_LOG_LEVEL];
pthread_mutex_t mutex;

void *count_logs(void *arg) {
    FILE *file = (FILE *)arg;
    char log_line[MAX_LOG_LINE];

    while (fgets(log_line, sizeof(log_line), file)) {
        pthread_mutex_lock(&mutex);
        if (strstr(log_line, "[INFO]")) {
            logCounts[0].count++;
        } else if (strstr(log_line, "[WARNING]")) {
            logCounts[1].count++;
        } else if (strstr(log_line, "[ERROR]")) {
            logCounts[2].count++;
        }
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

void *print_counts(void *arg) {
    while (1) {
        pthread_mutex_lock(&mutex);
        printf("\nCurrent Log Counts:\n");
        printf("[INFO] Count: %d\n", logCounts[0].count);
        printf("[WARNING] Count: %d\n", logCounts[1].count);
        printf("[ERROR] Count: %d\n", logCounts[2].count);
        pthread_mutex_unlock(&mutex);
        sleep(5); // Adjust the interval as needed
    }
    return NULL;
}

int main() {
    pthread_t threads[2];
    FILE *log_file = fopen("logfile.txt", "r");
    if (!log_file) {
        perror("Unable to open logfile.txt");
        return EXIT_FAILURE;
    }

    // Initialize logCounts
    logCounts[0].level = "INFO";
    logCounts[1].level = "WARNING";
    logCounts[2].level = "ERROR";
    for (int i = 0; i < MAX_LOG_LEVEL; i++) {
        logCounts[i].count = 0;
    }

    // Initialize mutex
    if (pthread_mutex_init(&mutex, NULL) != 0) {
        perror("Mutex initialization failed");
        fclose(log_file);
        return EXIT_FAILURE;
    }

    // Create threads to count logs
    if (pthread_create(&threads[0], NULL, count_logs, log_file) != 0) {
        perror("Failed to create counting thread");
        fclose(log_file);
        return EXIT_FAILURE;
    }

    // Create thread to print counts
    if (pthread_create(&threads[1], NULL, print_counts, NULL) != 0) {
        perror("Failed to create printing thread");
        fclose(log_file);
        return EXIT_FAILURE;
    }

    // Wait for the counting thread to finish
    pthread_join(threads[0], NULL);

    // Cleanup
    printf("Final Log Counts:\n");
    printf("[INFO] Count: %d\n", logCounts[0].count);
    printf("[WARNING] Count: %d\n", logCounts[1].count);
    printf("[ERROR] Count: %d\n", logCounts[2].count);

    // Clean up mutex
    pthread_mutex_destroy(&mutex);
    fclose(log_file);
    return EXIT_SUCCESS;
}