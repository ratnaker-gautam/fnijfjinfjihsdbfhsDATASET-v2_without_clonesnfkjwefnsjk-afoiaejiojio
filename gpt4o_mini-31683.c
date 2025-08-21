//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define LOG_FILE "/var/log/auth.log" // Path to the log file to monitor
#define MAX_LINE_LENGTH 256
#define SUSPICIOUS_THRESHOLD 3 // Number of failed attempts to trigger an alert

typedef struct {
    char ip[16]; // Storing IP address
    int failed_attempts; // Count of failed attempts
} IntrusionRecord;

IntrusionRecord records[100]; // Store records for up to 100 IPs
int record_count = 0;

void log_suspicious_activity(const char *ip) {
    printf("ALERT: Suspicious activity detected from IP: %s\n", ip);
}

void check_login_attempt(const char *line) {
    char ip[16];
    if (sscanf(line, "Failed password for invalid user %*s from %15s", ip) == 1) {
        for (int i = 0; i < record_count; i++) {
            if (strcmp(records[i].ip, ip) == 0) {
                records[i].failed_attempts++;
                if (records[i].failed_attempts >= SUSPICIOUS_THRESHOLD) {
                    log_suspicious_activity(ip);
                }
                return;
            }
        }
        // New IP entry
        strcpy(records[record_count].ip, ip);
        records[record_count].failed_attempts = 1;
        record_count++;
    }
}

void monitor_log_file() {
    FILE *log_file = fopen(LOG_FILE, "r");
    if (!log_file) {
        perror("Failed to open log file");
        exit(EXIT_FAILURE);
    }

    // Move to the end of the file for monitoring
    fseek(log_file, 0, SEEK_END);
    
    while (1) {
        char line[MAX_LINE_LENGTH];

        // Read new lines from the log file
        if (fgets(line, sizeof(line), log_file) != NULL) {
            check_login_attempt(line);
        } else {
            usleep(100000); // Sleep for a while before checking again
        }
    }

    fclose(log_file);
}

int main() {
    printf("Intrusion Detection System started...\n");
    monitor_log_file();
    return 0;
}