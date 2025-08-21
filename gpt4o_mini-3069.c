//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define LOG_FILE "system_log.txt"
#define SUSPICIOUS_ENTRIES 5
#define BUFFER_SIZE 256

const char* suspicious_patterns[SUSPICIOUS_ENTRIES] = {
    "failed password",
    "unauthorized access",
    "root login",
    "execve failed",
    "suspicious user"
};

void monitor_logs() {
    FILE *log_file;
    char buffer[BUFFER_SIZE];
    int found;
    
    log_file = fopen(LOG_FILE, "r");
    if (log_file == NULL) {
        perror("Error opening log file");
        exit(EXIT_FAILURE);
    }

    while (fgets(buffer, BUFFER_SIZE, log_file) != NULL) {
        found = 0;
        for (int i = 0; i < SUSPICIOUS_ENTRIES; i++) {
            if (strstr(buffer, suspicious_patterns[i]) != NULL) {
                printf("Suspicious activity detected: %s", buffer);
                found = 1;
                break;
            }
        }
        if (found) {
            // Log this suspicious event or take action here
        }
    }

    fclose(log_file);
}

void simulate_log_entries() {
    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        perror("Error opening log file for writing");
        exit(EXIT_FAILURE);
    }

    fprintf(log_file, "User1: failed password attempt\n");
    fprintf(log_file, "User2: executed unauthorized access\n");
    fprintf(log_file, "User3: root login attempt\n");
    fprintf(log_file, "User4: execve failed for command\n");
    fprintf(log_file, "User5: suspicious user activity detected\n");

    fclose(log_file);
}

int main() {
    printf("Starting Intrusion Detection System...\n");
    
    // Simulate log entries
    simulate_log_entries();

    // Monitor the system logs for suspicious activities
    monitor_logs();

    return 0;
}