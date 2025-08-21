//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define LOG_FILE "system.log"
#define ALERT_FILE "alert.log"

void checkForIntrusions(FILE *logFile);
void logAlert(const char *message);
int isSuspicious(const char *line);

int main() {
    FILE *logFile = fopen(LOG_FILE, "r");
    if (logFile == NULL) {
        perror("Error opening log file");
        return EXIT_FAILURE;
    }

    printf("Monitoring %s for suspicious activity...\n", LOG_FILE);
    checkForIntrusions(logFile);

    fclose(logFile);
    return EXIT_SUCCESS;
}

void checkForIntrusions(FILE *logFile) {
    char line[MAX_LINE_LENGTH];

    while (fgets(line, sizeof(line), logFile) != NULL) {
        if (isSuspicious(line)) {
            printf("Suspicious activity detected: %s", line);
            logAlert(line);
        }
    }
}

void logAlert(const char *message) {
    FILE *alertFile = fopen(ALERT_FILE, "a");
    if (alertFile == NULL) {
        perror("Error opening alert file");
        return;
    }

    fprintf(alertFile, "ALERT: %s", message);
    fclose(alertFile);
}

int isSuspicious(const char *line) {
    // Define suspicious patterns
    char *suspiciousPatterns[] = {
        "Failed password",
        "Invalid user",
        "Root access",
        "Unauthorized access",
        "Malware detected",
        "Brute force attempt"
    };

    for (int i = 0; i < sizeof(suspiciousPatterns) / sizeof(suspiciousPatterns[0]); i++) {
        if (strstr(line, suspiciousPatterns[i]) != NULL) {
            return 1; // Suspicious activity detected
        }
    }
    return 0; // No suspicious activity
}