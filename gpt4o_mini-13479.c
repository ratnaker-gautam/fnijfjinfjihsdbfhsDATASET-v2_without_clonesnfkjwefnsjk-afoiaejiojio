//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define BUFFER_SIZE 256
#define MAX_RULES 10
#define MAX_LOG_ENTRIES 100

typedef struct {
    char rule[BUFFER_SIZE];
    int action; // 0 for alert, 1 for block
} DetectionRule;

typedef struct {
    char logEntry[BUFFER_SIZE];
    int isAlerted;
} LogEntry;

DetectionRule rules[MAX_RULES];
LogEntry logEntries[MAX_LOG_ENTRIES];
int logCount = 0;
int ruleCount = 0;

pthread_mutex_t logMutex;

void *monitorLog(void *arg);
void *checkIntrusion(void *arg);
void addDetectionRule(const char *rule, int action);
void logEvent(const char *event);
void showAlerts();

int main(void) {
    pthread_t logThread, detectionThread;

    pthread_mutex_init(&logMutex, NULL);
    
    // Adding some detection rules
    addDetectionRule("failed login attempt", 0);
    addDetectionRule("drop in traffic rate", 1);
    addDetectionRule("unexpected server shutdown", 0);
    
    // Create threads for monitoring logs and checking for intrusion
    pthread_create(&logThread, NULL, monitorLog, NULL);
    pthread_create(&detectionThread, NULL, checkIntrusion, NULL);

    pthread_join(logThread, NULL);
    pthread_join(detectionThread, NULL);

    pthread_mutex_destroy(&logMutex);
    return 0;
}

void *monitorLog(void *arg) {
    char buffer[BUFFER_SIZE];
    while (1) {
        // Simulating log entries
        snprintf(buffer, sizeof(buffer), "Log Entry: %d - some event occurred", logCount + 1);
        logEvent(buffer);
        sleep(2); // sleep for 2 seconds before next log entry
    }
    return NULL;
}

void *checkIntrusion(void *arg) {
    char *logPattern;
    while (1) {
        pthread_mutex_lock(&logMutex);
        for (int i = 0; i < logCount; ++i) {
            for (int j = 0; j < ruleCount; ++j) {
                logPattern = strstr(logEntries[i].logEntry, rules[j].rule);
                if (logPattern != NULL && !logEntries[i].isAlerted) {
                    printf("Alert! Detected Rule: %s in Log: %s\n", rules[j].rule, logEntries[i].logEntry);
                    logEntries[i].isAlerted = 1; // Mark as alerted
                }
            }
        }
        pthread_mutex_unlock(&logMutex);
        sleep(3); // sleep for 3 seconds before the next check
    }
    return NULL;
}

void addDetectionRule(const char *rule, int action) {
    if (ruleCount < MAX_RULES) {
        strncpy(rules[ruleCount].rule, rule, BUFFER_SIZE);
        rules[ruleCount].action = action;
        ruleCount++;
    } else {
        printf("Warning: Maximum rule count reached.\n");
    }
}

void logEvent(const char *event) {
    pthread_mutex_lock(&logMutex);
    if (logCount < MAX_LOG_ENTRIES) {
        strncpy(logEntries[logCount].logEntry, event, BUFFER_SIZE);
        logEntries[logCount].isAlerted = 0; // Not alerted initially
        logCount++;
    } else {
        printf("Warning: Log capacity reached. Oldest log will be discarded.\n");
        // Shift logs left to make space for new entry
        for (int i = 1; i < logCount; ++i) {
            logEntries[i - 1] = logEntries[i];
        }
        strncpy(logEntries[logCount - 1].logEntry, event, BUFFER_SIZE);
    }
    pthread_mutex_unlock(&logMutex);
}

void showAlerts() {
    pthread_mutex_lock(&logMutex);
    for (int i = 0; i < logCount; ++i) {
        if (logEntries[i].isAlerted) {
            printf("Alerted Log Entry: %s\n", logEntries[i].logEntry);
        }
    }
    pthread_mutex_unlock(&logMutex);
}