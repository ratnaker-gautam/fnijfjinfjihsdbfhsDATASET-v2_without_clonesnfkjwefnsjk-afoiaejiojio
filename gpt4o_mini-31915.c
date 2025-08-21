//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_ENTRIES 100
#define LOG_ENTRY_SIZE 256
#define SUSPICIOUS_ACTIVITY_THRESHOLD 3

typedef struct {
    char timestamp[20];
    char activity[LOG_ENTRY_SIZE];
} LogEntry;

typedef struct {
    LogEntry entries[MAX_LOG_ENTRIES];
    int count;
} Log;

void addLogEntry(Log *log, const char *activity) {
    if (log->count >= MAX_LOG_ENTRIES) {
        printf("Log is full! Cannot add more entries.\n");
        return;
    }
    
    time_t now = time(NULL);
    strftime(log->entries[log->count].timestamp, sizeof(log->entries[log->count].timestamp), "%Y-%m-%d %H:%M:%S", localtime(&now));
    strncpy(log->entries[log->count].activity, activity, LOG_ENTRY_SIZE);
    log->count++;
}

void printLog(Log *log) {
    printf("\n--- Activity Log ---\n");
    for (int i = 0; i < log->count; i++) {
        printf("[%s] %s\n", log->entries[i].timestamp, log->entries[i].activity);
    }
    printf("--------------------\n");
}

void detectIntrusion(Log *log) {
    int suspiciousActivitiesCount = 0;
    printf("\n--- Intrusion Detection Report ---\n");
    for (int i = 0; i < log->count; i++) {
        if (strstr(log->entries[i].activity, "failed login") || strstr(log->entries[i].activity, "unauthorized access")) {
            suspiciousActivitiesCount++;
            printf("Suspicious activity detected: %s\n", log->entries[i].activity);
        }
    }

    if (suspiciousActivitiesCount >= SUSPICIOUS_ACTIVITY_THRESHOLD) {
        printf("ALERT: Multiple suspicious activities detected! Possible Intrusion!\n");
    } else {
        printf("No significant intrusion detected.\n");
    }
    printf("-----------------------------------\n");
}

int main() {
    Log activityLog = { .count = 0 };
    char activity[LOG_ENTRY_SIZE];
    
    printf("Welcome to the Intrusion Detection System.\n");
    
    while (1) {
        printf("Enter an activity (or type 'exit' to quit): ");
        fgets(activity, LOG_ENTRY_SIZE, stdin);
        activity[strcspn(activity, "\n")] = 0; // Remove newline character
        
        if (strcmp(activity, "exit") == 0) break;

        addLogEntry(&activityLog, activity);
        printLog(&activityLog);
        detectIntrusion(&activityLog);
    }
    
    printf("Exiting the Intrusion Detection System. Stay secure!\n");
    
    return 0;
}