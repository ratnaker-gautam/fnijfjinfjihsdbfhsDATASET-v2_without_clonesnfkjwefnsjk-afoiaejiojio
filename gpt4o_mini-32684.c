//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: complete
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<stdbool.h>
#include<unistd.h>
#include<fcntl.h>
#include<sys/types.h>
#include<sys/stat.h>
#include<time.h>

#define MAX_LOG_ENTRIES 1000
#define LOG_FILE "intrusion_log.txt"

typedef struct LogEntry {
    char timestamp[30];
    char event[256];
} LogEntry;

LogEntry intrusionLog[MAX_LOG_ENTRIES];
int logCount = 0;

void addLogEntry(const char *event) {
    if (logCount < MAX_LOG_ENTRIES) {
        time_t now = time(NULL);
        strftime(intrusionLog[logCount].timestamp, sizeof(intrusionLog[logCount].timestamp), "%Y-%m-%d %H:%M:%S", localtime(&now));
        strncpy(intrusionLog[logCount].event, event, sizeof(intrusionLog[logCount].event) - 1);
        logCount++;
    } else {
        printf("Log is full!\n");
    }
}

void saveLogsToFile() {
    FILE *file = fopen(LOG_FILE, "a");
    if (file) {
        for (int i = 0; i < logCount; i++) {
            fprintf(file, "%s - %s\n", intrusionLog[i].timestamp, intrusionLog[i].event);
        }
        fclose(file);
        printf("Logs saved to %s\n", LOG_FILE);
    } else {
        perror("Error opening log file");
    }
}

void monitorActivity(bool suspiciousActivity) {
    if (suspiciousActivity) {
        addLogEntry("Suspicious activity detected!");
        printf("Alert: Suspicious activity detected!\n");
    } else {
        addLogEntry("Normal activity detected.");
    }
}

void displayLogs() {
    printf("Displaying logs:\n");
    for (int i = 0; i < logCount; i++) {
        printf("%s - %s\n", intrusionLog[i].timestamp, intrusionLog[i].event);
    }
}

bool checkForIntrusion() {
    // Example intrusion detection logic (replace with real checks)
    // This simulates random suspicious behavior
    return (rand() % 10) < 3; // 30% chance of detecting suspicious activity
}

int main() {
    srand(time(NULL));
    printf("Starting Intrusion Detection System...\n");

    // Monitoring loop
    for (int i = 0; i < 10; i++) { // Simulate 10 monitoring intervals
        sleep(1); // Pause for 1 second

        bool suspiciousActivity = checkForIntrusion();
        monitorActivity(suspiciousActivity);
    }

    printf("Finished monitoring. Saving logs...\n");
    saveLogsToFile();
    displayLogs();

    return 0;
}