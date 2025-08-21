//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>

#define LOG_FILE "/var/log/auth.log" // Example log file
#define MAX_LINE_LENGTH 256
#define MAX_ATTEMPTS 5

typedef struct {
    char ip_address[16];
    char timestamp[20];
} AccessAttempt;

void log_error(const char *message) {
    FILE *log_fp = fopen("ids_errors.log", "a");
    if (log_fp) {
        fprintf(log_fp, "ERROR: %s\n", message);
        fclose(log_fp);
    }
}

bool is_suspect(const AccessAttempt *attempt, const AccessAttempt *known_attempts, int attempt_count) {
    for (int i = 0; i < attempt_count; i++) {
        if (strcmp(attempt->ip_address, known_attempts[i].ip_address) == 0) {
            return true;
        }
    }
    return false;
}

void monitor_log_file() {
    FILE *log_fp = fopen(LOG_FILE, "r");
    if (!log_fp) {
        log_error("Failed to open log file.");
        return;
    }

    char line[MAX_LINE_LENGTH];
    AccessAttempt attempts[MAX_ATTEMPTS];
    int attempt_count = 0;

    while (fgets(line, sizeof(line), log_fp)) {
        if (strstr(line, "Failed password for") != NULL) {
            AccessAttempt new_attempt;
            sscanf(line, "%*s %s %*s %*s %*s %*s %s", new_attempt.ip_address, new_attempt.timestamp);

            if (is_suspect(&new_attempt, attempts, attempt_count)) {
                printf("Suspect access attempt from IP: %s at %s\n", new_attempt.ip_address, new_attempt.timestamp);
            } else {
                attempts[attempt_count++] = new_attempt;

                if (attempt_count >= MAX_ATTEMPTS) {
                    attempt_count = 0; // Reset the count after reaching max attempts
                }
            }
        }
    }

    fclose(log_fp);
}

int main(int argc, char *argv[]) {
    while (true) {
        printf("Monitoring log file for unauthorized access attempts...\n");
        monitor_log_file();
        sleep(10); // Check the log file every 10 seconds
    }

    return 0;
}