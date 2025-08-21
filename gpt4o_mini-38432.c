//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 100
#define MAX_LOGS 1000
#define THRESHOLD 3

typedef struct {
    char username[50];
    int failedAttempts;
} UserRecord;

typedef struct {
    char username[50];
    char action[10]; // "LOGIN" or "FAILED"
} LogEntry;

LogEntry logs[MAX_LOGS];
int logCount = 0;
UserRecord userRecords[MAX_USERS];
int userCount = 0;

void addLogEntry(const char *username, const char *action) {
    strcpy(logs[logCount].username, username);
    strcpy(logs[logCount].action, action);
    logCount++;
}

void recordUser(const char *username) {
    for (int i = 0; i < userCount; i++) {
        if (strcmp(userRecords[i].username, username) == 0) {
            return; // User already recorded
        }
    }
    
    strcpy(userRecords[userCount].username, username);
    userRecords[userCount].failedAttempts = 0;
    userCount++;
}

void analyzeLogs(int index) {
    if (index >= logCount) return; // Base case: if we have processed all logs

    if (strcmp(logs[index].action, "FAILED") == 0) {
        recordUser(logs[index].username);
        for (int i = 0; i < userCount; i++) {
            if (strcmp(userRecords[i].username, logs[index].username) == 0) {
                userRecords[i].failedAttempts++;
            }
        }
    }

    analyzeLogs(index + 1); // Recursive call to analyze the next log entry
}

void reportIntrusions() {
    printf("Potential Intrusion Reports:\n");
    int found = 0;

    for (int i = 0; i < userCount; i++) {
        if (userRecords[i].failedAttempts > THRESHOLD) {
            printf("User: %s, Failed Attempts: %d\n", userRecords[i].username, userRecords[i].failedAttempts);
            found = 1;
        }
    }
    
    if (!found) {
        printf("No potential intrusions detected.\n");
    }
}

int main() {
    // Demo log entries
    addLogEntry("user1", "FAILED");
    addLogEntry("user2", "LOGIN");
    addLogEntry("user1", "FAILED");
    addLogEntry("user1", "FAILED");
    addLogEntry("user3", "LOGIN");
    addLogEntry("user2", "FAILED");
    addLogEntry("user1", "FAILED");
    addLogEntry("user2", "LOGIN");
    addLogEntry("user3", "FAILED");
    addLogEntry("user1", "LOGIN");
    addLogEntry("user4", "FAILED");
    addLogEntry("user1", "FAILED");

    analyzeLogs(0); // Start analyzing from the first log entry
    reportIntrusions(); // Report any detected intrusions

    return 0;
}