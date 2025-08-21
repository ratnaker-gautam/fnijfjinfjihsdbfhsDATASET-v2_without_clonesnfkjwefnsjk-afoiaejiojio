//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_LINE_LENGTH 256
#define LOG_FILE_PATH "/var/log/syslog"
#define SUSPICIOUS_PATTERN "failed password"

typedef struct {
    FILE *file;
    char *pattern;
} monitor_data;

void *monitor_log_file(void *arg) {
    monitor_data *data = (monitor_data *)arg;
    char line[MAX_LINE_LENGTH];

    while (1) {
        // Read new lines from the log file
        if (fgets(line, sizeof(line), data->file) != NULL) {
            if (strstr(line, data->pattern) != NULL) {
                printf("Warning: Suspicious activity detected!\n");
                printf("Detected: %s", line);
            }
        }
        // Sleep for a while to avoid busy-waiting
        usleep(500000); // 0.5 second
    }
    return NULL;
}

void setup_monitoring(const char *file_path, const char *pattern) {
    FILE *logFile = fopen(file_path, "r");
    if (logFile == NULL) {
        perror("Error opening log file");
        exit(EXIT_FAILURE);
    }

    // Move to the end of the file (tail the log)
    fseek(logFile, 0, SEEK_END);

    monitor_data data = {logFile, (char *)pattern};
    pthread_t tid;

    // Create a thread to monitor the log file
    if (pthread_create(&tid, NULL, monitor_log_file, (void *)&data) != 0) {
        perror("Error creating thread");
        fclose(logFile);
        exit(EXIT_FAILURE);
    }

    // Wait for the thread to finish (it won't in this case)
    pthread_join(tid, NULL);
}

int main() {
    printf("Starting Intrusion Detection System...\n");
    setup_monitoring(LOG_FILE_PATH, SUSPICIOUS_PATTERN);
    return 0; // This point will likely never be reached
}