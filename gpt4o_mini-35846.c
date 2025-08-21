//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define LOG_FILE "/var/log/auth.log"
#define ALERT_FILE "alerts.txt"
#define MAX_LINE_LENGTH 256
#define MAX_FAILED_ATTEMPTS 5

// Function to read log file and check for failed login attempts
void check_logs() {
    FILE *log_file;
    FILE *alert_file;
    char line[MAX_LINE_LENGTH];
    int failed_attempts = 0;

    log_file = fopen(LOG_FILE, "r");
    if (!log_file) {
        perror("Error opening log file");
        exit(EXIT_FAILURE);
    }

    while (fgets(line, sizeof(line), log_file)) {
        // Check for failed login attempt pattern in the log line
        if (strstr(line, "Failed password") != NULL) {
            failed_attempts++;
            printf("%s", line); // Print to console as well
        }

        // Check if failed attempts exceed threshold
        if (failed_attempts >= MAX_FAILED_ATTEMPTS) {
            // Log alert to alert file
            alert_file = fopen(ALERT_FILE, "a");
            if (alert_file) {
                fprintf(alert_file, "ALERT: %d failed login attempts detected!\n", failed_attempts);
                fclose(alert_file);
            } else {
                perror("Error opening alert file");
            }
            // Break out of the loop if threshold exceeded
            break;
        }
    }

    fclose(log_file);
}

// Main function to run intrusion detection
int main() {
    while (1) {
        printf("Checking logs for intrusion detection...\n");
        check_logs();
        printf("Check complete. Waiting for next check...\n\n");
        sleep(10); // Sleep for 10 seconds before the next check
    }
    return 0;
}