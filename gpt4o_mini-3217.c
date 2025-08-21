//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_LOG_ENTRIES 100
#define LOG_ENTRY_SIZE 256
#define SENSE_THRESHOLD 70

typedef struct {
    char timestamp[20];
    char log[LOG_ENTRY_SIZE];
} LogEntry;

LogEntry logEntries[MAX_LOG_ENTRIES];
int logCount = 0;

void recordLog(const char *message) {
    if (logCount >= MAX_LOG_ENTRIES) {
        printf("Log Full! Overwriting the oldest entry.\n");
        logCount = 0; // Reset log count to start overwriting
    }
    time_t now = time(NULL);
    strftime(logEntries[logCount].timestamp, sizeof(logEntries[logCount].timestamp), "%Y-%m-%d %H:%M:%S", localtime(&now));
    strncpy(logEntries[logCount].log, message, LOG_ENTRY_SIZE);
    logEntries[logCount].log[LOG_ENTRY_SIZE - 1] = '\0'; // Ensure null-termination
    logCount++;
}

void displayLog() {
    printf("\n=== Intrusion Log ===\n");
    for (int i = 0; i < logCount; i++) {
        printf("[%s] %s\n", logEntries[i].timestamp, logEntries[i].log);
    }
    printf("======================\n");
}

int sensorAlertLevel() {
    // Simulate random sensor input
    // In a real world scenario, it would read from actual sensors
    return rand() % 100;
}

void monitorSensors() {
    printf("Monitoring the post-apocalyptic ruins...\n");
    while (1) {
        int alertLevel = sensorAlertLevel();
        printf("Sensor alert level: %d\n", alertLevel);
        
        if (alertLevel > SENSE_THRESHOLD) {
            recordLog("Intrusion Detected! Be on high alert!");
        }
        
        displayLog();
        sleep(5); // Slow down the monitoring to not overwhelm
    }
}

void printIntroduction() {
    printf("===================================\n");
    printf("  POST-APOCALYPTIC INTRUSION SYSTEM \n");
    printf("===================================\n");
    printf("Tracking disturbances in the wasteland...\n");
}

int main() {
    srand(time(0)); // Seed for random number generation
    printIntroduction();
    monitorSensors();

    return 0;
}