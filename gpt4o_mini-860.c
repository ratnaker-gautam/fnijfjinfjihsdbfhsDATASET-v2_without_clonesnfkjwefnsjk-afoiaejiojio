//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_LOG_SIZE 1024
#define ALERT_THRESHOLD 5
#define LOG_FILE "system_log.txt"
#define IDS_DB "ids_database.txt"

void log_event(const char *event) {
    FILE *logfile = fopen(LOG_FILE, "a");
    if (logfile == NULL) {
        perror("Could not open log file");
        return;
    }
    fprintf(logfile, "%s\n", event);
    fclose(logfile);
}

void check_and_alert(int anomaly_count) {
    if (anomaly_count >= ALERT_THRESHOLD) {
        printf("Alert! Detected %d anomalies. Possible intrusion detected!\n", anomaly_count);
    }
}

void record_anomaly(const char *anomaly) {
    log_event(anomaly);
}

int is_suspicious_activity(const char *event) {
    // Sample rule: Any 'failed password' event is suspicious
    if (strstr(event, "failed password") != NULL) {
        return 1; // Suspected anomaly
    }
    return 0; // Not suspicious
}

void read_system_log() {
    int fd = open(LOG_FILE, O_RDONLY);
    if (fd < 0) {
        perror("Could not open system log file");
        return;
    }

    char buffer[MAX_LOG_SIZE];
    while (read(fd, buffer, sizeof(buffer) - 1) > 0) {
        buffer[MAX_LOG_SIZE - 1] = '\0'; // Null-terminate the buffer
        char *line = strtok(buffer, "\n");
        while (line != NULL) {
            if (is_suspicious_activity(line)) {
                record_anomaly(line);
            }
            line = strtok(NULL, "\n");
        }
    }
    close(fd);
}

int parse_ids_database() {
    FILE *ids_db = fopen(IDS_DB, "r");
    if (!ids_db) {
        perror("Could not open IDS database");
        return -1;
    }

    char rule[MAX_LOG_SIZE];
    int anomaly_count = 0;

    while (fgets(rule, sizeof(rule), ids_db)) {
        // Process each IDS rule
        rule[strcspn(rule, "\n")] = 0; // Remove newline character
        printf("Analyzing rule: %s\n", rule);
        // Here, we could add conditions to consider anomalies based on rules.
        anomaly_count++;
    }

    fclose(ids_db);
    return anomaly_count;
}

void monitor_system() {
    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) { // Child process
        while (1) {
            read_system_log();
            sleep(10); // Monitor every 10 seconds
        }
    } else { // Parent process
        int anomaly_count = parse_ids_database();
        check_and_alert(anomaly_count);
    }
}

int main() {
    printf("Intrusion Detection System Initialized.\n");
    monitor_system();
    return 0;
}