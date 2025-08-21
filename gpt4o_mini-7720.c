//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <pthread.h>
#include <signal.h>
#include <stdbool.h>

#define LOG_FILE "system.log"
#define PATTERN "Unauthorized Access"
#define BUFFER_SIZE 256

volatile sig_atomic_t keep_running = 1;

void handle_signal(int sig) {
    keep_running = 0;
}

void* monitor_log(void* arg) {
    FILE* log_file = fopen(LOG_FILE, "r");
    if (log_file == NULL) {
        perror("Error opening log file");
        return NULL;
    }

    fseek(log_file, 0, SEEK_END); // Move to the end of the file
    while (keep_running) {
        char buffer[BUFFER_SIZE];
        if (fgets(buffer, sizeof(buffer), log_file) != NULL) {
            if (strstr(buffer, PATTERN) != NULL) {
                printf("Intrusion detected: %s", buffer);
            }
        } else {
            usleep(200000); // Sleep for 200 ms if no new data
        }

        fflush(log_file);
        fseek(log_file, 0, SEEK_END); // Keep the pointer at the end
    }

    fclose(log_file);
    return NULL;
}

void generate_log_entries() {
    FILE* log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        perror("Error opening log file for writing");
        return;
    }

    // Simulate some log entries
    fprintf(log_file, "Normal operation...\n");
    fprintf(log_file, "User logged in...\n");
    fprintf(log_file, "Unauthorized Access attempt by USER_X\n");
    fprintf(log_file, "Normal operation...\n");

    fclose(log_file);
}

int main() {
    // Handle SIGINT for graceful termination
    signal(SIGINT, handle_signal);

    // Start log monitoring thread
    pthread_t log_thread;
    if (pthread_create(&log_thread, NULL, monitor_log, NULL) != 0) {
        perror("Failed to create thread");
        return 1;
    }

    // Simulate log entries being generated
    for (int i = 0; i < 5; i++) {
        generate_log_entries();
        sleep(1);
    }

    // Wait for the monitoring thread to finish
    pthread_join(log_thread, NULL);
    
    printf("Monitoring stopped. Exiting...\n");
    return 0;
}