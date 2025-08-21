//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_READINGS 100
#define HIGH_TEMP_THRESHOLD 75
#define LOW_TEMP_THRESHOLD 30
#define TEMP_LOG_FILE "temperature_log.txt"

pthread_mutex_t lock;

void* generate_temperature(void* arg) {
    FILE* log_file = fopen(TEMP_LOG_FILE, "a");
    if (log_file == NULL) {
        perror("Failed to open log file");
        return NULL;
    }

    for (int i = 0; i < NUM_READINGS; i++) {
        // Simulate random temperature between 20 and 100
        int temperature = rand() % 81 + 20;

        // Lock mutex to protect file access
        pthread_mutex_lock(&lock);
        fprintf(log_file, "Temperature Reading %d: %d\n", i + 1, temperature);
        fflush(log_file);
        pthread_mutex_unlock(&lock);

        // Check temperature thresholds
        if (temperature > HIGH_TEMP_THRESHOLD) {
            printf("Alert! High temperature detected: %d at Reading %d\n", temperature, i + 1);
        } else if (temperature < LOW_TEMP_THRESHOLD) {
            printf("Alert! Low temperature detected: %d at Reading %d\n", temperature, i + 1);
        }

        // Sleep for a second to simulate a delay between readings
        sleep(1);
    }

    fclose(log_file);
    return NULL;
}

void* monitor_temperature(void* arg) {
    FILE* log_file = fopen(TEMP_LOG_FILE, "r");
    if (log_file == NULL) {
        perror("Failed to open log file");
        return NULL;
    }

    while (1) {
        pthread_mutex_lock(&lock);

        // Move the file pointer to the beginning and read lines
        rewind(log_file);
        char line[100];
        printf("Latest temperature readings:\n");
        while (fgets(line, sizeof(line), log_file)) {
            printf("%s", line);
        }

        pthread_mutex_unlock(&lock);
        // Sleep for 5 seconds to monitor the latest readings
        sleep(5);
    }

    fclose(log_file);
    return NULL;
}

int main() {
    srand(time(NULL));

    pthread_t temp_thread, monitor_thread;
    pthread_mutex_init(&lock, NULL);

    // Create threads
    pthread_create(&temp_thread, NULL, generate_temperature, NULL);
    pthread_create(&monitor_thread, NULL, monitor_temperature, NULL);

    // Wait for the temperature generation to finish
    pthread_join(temp_thread, NULL);

    // The monitor thread will run indefinitely, so we can either kill it or manage its lifecycle properly
    pthread_cancel(monitor_thread);
    pthread_join(monitor_thread, NULL);

    pthread_mutex_destroy(&lock);

    return 0;
}