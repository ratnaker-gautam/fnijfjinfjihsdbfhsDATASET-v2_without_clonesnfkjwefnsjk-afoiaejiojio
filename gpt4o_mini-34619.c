//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>

#define MAX_LOG_ENTRIES 100
#define MAX_STRING_LENGTH 256

typedef struct {
    time_t timestamp;
    char user[MAX_STRING_LENGTH];
    char action[MAX_STRING_LENGTH];
    char status[MAX_STRING_LENGTH];
} LogEntry;

LogEntry logEntries[MAX_LOG_ENTRIES];
int logCount = 0;

void logAction(const char *user, const char *action, const char *status) {
    if (logCount >= MAX_LOG_ENTRIES) {
        printf("Log is full. Cannot log new entries.\n");
        return;
    }

    logEntries[logCount].timestamp = time(NULL);
    strncpy(logEntries[logCount].user, user, MAX_STRING_LENGTH);
    strncpy(logEntries[logCount].action, action, MAX_STRING_LENGTH);
    strncpy(logEntries[logCount].status, status, MAX_STRING_LENGTH);
    logCount++;
}

void displayLogs() {
    printf("Timestamp\t\tUser\t\tAction\t\tStatus\n");
    printf("------------------------------------------------------\n");

    for (int i = 0; i < logCount; i++) {
        char timeString[26];
        struct tm* tm_info;

        tm_info = localtime(&logEntries[i].timestamp);
        strftime(timeString, sizeof(timeString), "%Y-%m-%d %H:%M:%S", tm_info);

        printf("%s\t%s\t%s\t%s\n", timeString, logEntries[i].user, logEntries[i].action, logEntries[i].status);
    }
}

int isMaliciousAction(const char *action) {
    const char *maliciousActions[] = {
        "alter_user_password",
        "drop_table",
        "delete_from_logs",
        "grant_privileges",
        "restart_service"
    };

    for (size_t i = 0; i < sizeof(maliciousActions) / sizeof(maliciousActions[0]); i++) {
        if (strcmp(action, maliciousActions[i]) == 0) {
            return 1; // Found a malicious action
        }
    }
    return 0; // No malicious action found
}

void auditAction(const char *user, const char *action) {
    if (isMaliciousAction(action)) {
        logAction(user, action, "Malicious action detected! Alerting admin.");
        printf("Alert: Malicious action by user %s - %s\n", user, action);
    } else {
        logAction(user, action, "Action performed successfully.");
        printf("Action by user %s logged: %s\n", user, action);
    }
}

int main() {
    char user[MAX_STRING_LENGTH];
    char action[MAX_STRING_LENGTH];
    char command[MAX_STRING_LENGTH];

    printf("Intrusion Detection System Simulation\n");

    while (1) {
        printf("Enter user (type 'exit' to quit): ");
        fgets(user, sizeof(user), stdin);
        user[strcspn(user, "\n")] = 0;  // Remove newline character
        
        if (strcmp(user, "exit") == 0) {
            break;
        }

        printf("Enter action: ");
        fgets(action, sizeof(action), stdin);
        action[strcspn(action, "\n")] = 0;  // Remove newline character
        
        auditAction(user, action);
    }

    displayLogs();

    return 0;
}