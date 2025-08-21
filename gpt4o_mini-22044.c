//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LOG_FILE "system.log" // Log file to monitor
#define THRESHOLD 5            // Number of failed attempts for alert
#define MAX_LINE_LENGTH 256    // Max characters per line in log

typedef struct {
    char ip_address[16];
    int failed_attempts;
} AlertEntry;

void initialize_alert_entry(AlertEntry *entry, const char *ip) {
    strncpy(entry->ip_address, ip, 15);
    entry->ip_address[15] = '\0'; // Ensure null-termination
    entry->failed_attempts = 1;
}

void increment_failed_attempts(AlertEntry *entry) {
    entry->failed_attempts++;
}

int already_alerted(AlertEntry *alerts, int count, const char *ip) {
    for (int i = 0; i < count; i++) {
        if (strcmp(alerts[i].ip_address, ip) == 0) {
            return i; // Return index of the existing alert
        }
    }
    return -1; // Not found
}

void log_alert(const char *ip) {
    printf("ALERT: More than %d failed attempts from IP: %s\n", THRESHOLD, ip);
}

void process_log_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Cannot open log file");
        return;
    }

    AlertEntry alerts[100] = {0}; // Array to hold alerts
    int alert_count = 0;

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        char *ip = strstr(line, "Failed login from");
        if (ip) {
            // Extract the IP address from the log line
            ip += strlen("Failed login from ");
            char *end = strchr(ip, '\n');
            if (end) {
                *end = '\0'; // Null-terminate the IP address
            }

            int index = already_alerted(alerts, alert_count, ip);
            if (index != -1) {
                increment_failed_attempts(&alerts[index]);
            } else {
                initialize_alert_entry(&alerts[alert_count], ip);
                alert_count++;
            }

            // Check if alert should be logged
            if (alerts[index].failed_attempts == THRESHOLD) {
                log_alert(ip);
            }
        }
    }

    fclose(file);
}

int main() {
    printf("Starting Intrusion Detection System...\n");
    process_log_file(LOG_FILE);
    printf("Finished processing log file.\n");
    return 0;
}