//Falcon2-11B DATASET v1.0 Category: Intrusion detection system ; Style: immersive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define the maximum number of logs to store
#define MAX_LOGS 100

// Define the structure for each log entry
typedef struct {
    char source[50];
    char timestamp[50];
    char message[100];
} LogEntry;

// Define the structure for the IDS
typedef struct {
    int logCount;
    LogEntry logs[MAX_LOGS];
} IDS;

// Function to initialize the IDS
void init_IDS(IDS *ids) {
    ids->logCount = 0;
}

// Function to add a new log entry to the IDS
void add_log(IDS *ids, char *source, char *timestamp, char *message) {
    LogEntry logEntry = {.source = source,.timestamp = timestamp,.message = message };
    if (ids->logCount < MAX_LOGS) {
        ids->logs[ids->logCount++] = logEntry;
    } else {
        printf("Logs exceeded maximum capacity. Ignoring this log entry.\n");
    }
}

// Function to print all log entries in the IDS
void print_logs(IDS *ids) {
    int i;
    for (i = 0; i < ids->logCount; i++) {
        printf("Source: %s, Timestamp: %s, Message: %s\n", ids->logs[i].source, ids->logs[i].timestamp, ids->logs[i].message);
    }
}

// Function to check for suspicious activity in the logs
int check_for_suspicious_activity(IDS *ids) {
    int suspiciousActivity = 0;
    for (int i = 0; i < ids->logCount; i++) {
        if (strcmp(ids->logs[i].source, "attack_ip") && strcmp(ids->logs[i].source, "target_ip")) {
            suspiciousActivity = 1;
            break;
        }
    }
    return suspiciousActivity;
}

int main() {
    IDS id;
    init_IDS(&id);

    // Add some log entries
    add_log(&id, "target_ip", "2022-01-01 10:00:00", "We've been attacked!");
    add_log(&id, "attack_ip", "2022-01-01 10:00:01", "Attack detected!");
    add_log(&id, "target_ip", "2022-01-01 10:00:02", "Attack detected!");
    add_log(&id, "target_ip", "2022-01-01 10:00:03", "Attack detected!");
    add_log(&id, "target_ip", "2022-01-01 10:00:04", "Attack detected!");

    // Print all log entries
    printf("Logs:\n");
    print_logs(&id);

    // Check for suspicious activity
    if (check_for_suspicious_activity(&id)) {
        printf("Suspicious activity detected!\n");
    } else {
        printf("No suspicious activity detected.\n");
    }

    return 0;
}