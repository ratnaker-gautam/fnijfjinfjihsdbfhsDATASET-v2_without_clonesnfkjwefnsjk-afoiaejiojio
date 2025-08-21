//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LOG_FILE "auth.log"  // Log file to monitor
#define THRESHOLD 5          // Threshold for failed login attempts
#define USERNAME "admin"     // User to check

void check_log_file(const char *filename);
int count_failed_attempts(FILE *file, const char *username);

int main() {
    printf("Intrusion Detection System Initialized...\n");

    // Check the log file for failed login attempts
    check_log_file(LOG_FILE);

    return 0;
}

void check_log_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening log file");
        exit(EXIT_FAILURE);
    }

    int count = count_failed_attempts(file, USERNAME);
    fclose(file);

    if (count > THRESHOLD) {
        printf("WARNING: %d failed login attempts detected for user '%s'\n", count, USERNAME);
    } else {
        printf("No unusual activity detected for user '%s' (Total failed attempts: %d)\n", USERNAME, count);
    }
}

int count_failed_attempts(FILE *file, const char *username) {
    char line[256];
    int failed_attempts = 0;

    while (fgets(line, sizeof(line), file)) {
        // Check if line contains failed attempt info for the specified user
        if (strstr(line, "Failed password for") && strstr(line, username)) {
            failed_attempts++;
        }
    }

    return failed_attempts;
}