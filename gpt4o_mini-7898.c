//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOGS 100
#define LOG_LEN 256

typedef struct {
    char log[LOG_LEN];
    time_t timestamp;
} LogEntry;

LogEntry logDatabase[MAX_LOGS];
int logCount = 0;

void logEvent(const char *event) {
    if (logCount >= MAX_LOGS) {
        printf("Log is full! Cannot log event: %s\n", event);
        return;
    }
    strncpy(logDatabase[logCount].log, event, LOG_LEN);
    logDatabase[logCount].timestamp = time(NULL);
    logCount++;
    printf("Logged Event: %s\n", event);
}

void displayLogs() {
    printf("\n--- Log Entries ---\n");
    for (int i = 0; i < logCount; i++) {
        printf("%s | %s", ctime(&logDatabase[i].timestamp), logDatabase[i].log);
    }
}

int checkForIntrusions() {
    const char *suspiciousPatterns[] = {
        "failed login",
        "unauthorized access",
        "root login",
        "SQL injection",
        NULL
    };

    for (int i = 0; i < logCount; i++) {
        for (const char **pattern = suspiciousPatterns; *pattern != NULL; pattern++) {
            if (strstr(logDatabase[i].log, *pattern)) {
                printf("Suspicious activity detected: %s | %s", ctime(&logDatabase[i].timestamp), logDatabase[i].log);
                return 1;
            }
        }
    }
    return 0;
}

void simulateLogging() {
    logEvent("User1 logged in");
    logEvent("User2 failed login attempt");
    logEvent("User1 logged out");
    logEvent("User3 unauthorized access attempt");
    logEvent("Database SQL injection attempt blocked");
    logEvent("User4 root login from remote IP");
}

int main() {
    printf("Simple Intrusion Detection System\n");

    // Simulate some events
    simulateLogging();

    // Display current logs
    displayLogs();

    // Check for intrusions
    if (checkForIntrusions()) {
        printf("ALERT: Intrusion detected!\n");
    } else {
        printf("No suspicious activity detected.\n");
    }

    return 0;
}