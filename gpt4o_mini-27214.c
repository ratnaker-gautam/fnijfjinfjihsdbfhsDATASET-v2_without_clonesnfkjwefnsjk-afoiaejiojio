//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LOG_FILE "/var/log/auth.log"
#define ALERT_FILE "alert_log.txt"
#define MAX_ATTEMPTS 5
#define TIME_FRAME 300 // 5 minutes

typedef struct {
    char username[50];
    time_t timestamp;
    int attempts;
} LoginAttempt;

void check_login_attempts(LoginAttempt* attempts, int* attempt_count) {
    FILE *fp = fopen(LOG_FILE, "r");
    if (fp == NULL) {
        perror("Error opening log file");
        return;
    }

    char line[256];
    while (fgets(line, sizeof(line), fp)) {
        char *pos;
        if ((pos = strstr(line, "Failed password for"))) {
            char user[50];
            sscanf(pos, "Failed password for %s", user);
            
            time_t now = time(NULL);
            time_t log_time = now; // Placeholder for log extraction
            
            // Assume we're parsing a timestamp from the log
            // For demo purposes, we'll treat all timestamps as now for simplicity

            int found = 0;
            for (int i = 0; i < *attempt_count; i++) {
                if (strcmp(attempts[i].username, user) == 0) {
                    if (difftime(now, attempts[i].timestamp) <= TIME_FRAME) {
                        attempts[i].attempts++;
                        found = 1;
                    } else {
                        attempts[i].timestamp = now;
                        attempts[i].attempts = 1;
                    }
                    break;
                }
            }
            if (!found && *attempt_count < MAX_ATTEMPTS) {
                strcpy(attempts[*attempt_count].username, user);
                attempts[*attempt_count].timestamp = now;
                attempts[*attempt_count].attempts = 1;
                (*attempt_count)++;
            }
        }
    }
    fclose(fp);
}

void log_alerts(LoginAttempt* attempts, int attempt_count) {
    FILE *alert_fp = fopen(ALERT_FILE, "a");
    if (alert_fp == NULL) {
        perror("Error opening alert log file");
        return;
    }

    time_t now = time(NULL);
    for (int i = 0; i < attempt_count; i++) {
        if (attempts[i].attempts > MAX_ATTEMPTS) {
            fprintf(alert_fp, "ALERT! User: %s has %d failed login attempts within the last 5 minutes\n", attempts[i].username, attempts[i].attempts);
        }
    }
    fclose(alert_fp);
}

int main() {
    LoginAttempt attempts[MAX_ATTEMPTS] = {0};
    int attempt_count = 0;

    while (1) {
        check_login_attempts(attempts, &attempt_count);
        log_alerts(attempts, attempt_count);
        // Reset attempts for periodic checks
        attempt_count = 0;
        sleep(60); // Check every minute
    }

    return 0;
}