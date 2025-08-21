//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_LOG_SIZE 1024
#define MAX_ALERTS 100
#define BUFFER_SIZE 256
#define LOG_FILE "/var/log/security.log"

// Struct to hold an alert
typedef struct {
    time_t timestamp;
    char message[BUFFER_SIZE];
} Alert;

// Global variables
Alert alerts[MAX_ALERTS];
int alert_count = 0;
pthread_mutex_t alert_mutex;

// Function to log alerts
void log_alert(const char *message) {
    FILE *file = fopen(LOG_FILE, "a");
    if (!file) {
        perror("Could not open log file");
        return;
    }

    time_t now = time(NULL);
    fprintf(file, "[%s] %s\n", ctime(&now), message);
    fclose(file);
}

// Function to analyze log entries
void *analyze_logs(void *arg) {
    FILE *file = fopen(LOG_FILE, "r");
    if (!file) {
        perror("Could not open log file for reading");
        return NULL;
    }

    char line[MAX_LOG_SIZE];
    while (fgets(line, sizeof(line), file)) {
        // Simple heuristic for detecting suspicious entries
        if (strstr(line, "Failed password") || strstr(line, "unknown user")) {
            pthread_mutex_lock(&alert_mutex);
            if (alert_count < MAX_ALERTS) {
                alerts[alert_count].timestamp = time(NULL);
                strncpy(alerts[alert_count].message, line, BUFFER_SIZE);
                alert_count++;
                log_alert(line);
            }
            pthread_mutex_unlock(&alert_mutex);
        }
    }
    fclose(file);
    return NULL;
}

// Function to display alerts
void display_alerts() {
    pthread_mutex_lock(&alert_mutex);
    for (int i = 0; i < alert_count; i++) {
        printf("[%s] %s", ctime(&alerts[i].timestamp), alerts[i].message);
    }
    pthread_mutex_unlock(&alert_mutex);
}

// Function to set up the monitoring system
void setup_monitoring() {
    pthread_mutex_init(&alert_mutex, NULL);

    pthread_t log_analysis_thread;
    if (pthread_create(&log_analysis_thread, NULL, analyze_logs, NULL)) {
        fprintf(stderr, "Error creating thread\n");
        exit(EXIT_FAILURE);
    }

    // Wait for thread to finish
    pthread_join(log_analysis_thread, NULL);
}

// Main function
int main() {
    printf("Intrusion Detection System Starting...\n");

    // Initialize monitoring
    setup_monitoring();

    while (1) {
        printf("Press 'd' to display alerts or 'q' to quit:\n");
        char choice = getchar();
        while (getchar() != '\n'); // Clear the input buffer

        if (choice == 'd') {
            display_alerts();
        } else if (choice == 'q') {
            break;
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    }

    pthread_mutex_destroy(&alert_mutex);
    printf("Exiting Intrusion Detection System...\n");
    return 0;
}