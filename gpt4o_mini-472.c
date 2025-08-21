//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_LOG_ENTRIES 100
#define SUSPICIOUS_THRESHOLD 5

typedef struct {
    char ipAddress[16];
    time_t timestamp;
} LogEntry;

LogEntry logEntries[MAX_LOG_ENTRIES];
int logCount = 0;

void recordLog(const char *ipAddress) {
    if (logCount < MAX_LOG_ENTRIES) {
        strncpy(logEntries[logCount].ipAddress, ipAddress, 15);
        logEntries[logCount].ipAddress[15] = '\0'; // Ensure null-termination
        logEntries[logCount].timestamp = time(NULL);
        logCount++;
    } else {
        // Log entry limit reached, shift entries
        for (int i = 1; i < MAX_LOG_ENTRIES; i++) {
            logEntries[i - 1] = logEntries[i];
        }
        strncpy(logEntries[MAX_LOG_ENTRIES - 1].ipAddress, ipAddress, 15);
        logEntries[MAX_LOG_ENTRIES - 1].ipAddress[15] = '\0';
        logEntries[MAX_LOG_ENTRIES - 1].timestamp = time(NULL);
    }
}

void checkForIntrusion(int count, const char *ipAddress) {
    int occurrences = 0;
    for (int i = 0; i < logCount; i++) {
        if (strcmp(logEntries[i].ipAddress, ipAddress) == 0) {
            occurrences++;
        }
    }

    if (occurrences >= SUSPICIOUS_THRESHOLD) {
        printf("ALERT! Suspicious activity detected from IP: %s [%d times]\n", ipAddress, occurrences);
    } else {
        // Recursively check for more logs
        if (count < logCount) {
            checkForIntrusion(count + 1, ipAddress);
        }
    }
}

void displayLogs() {
    printf("Current Log Entries:\n");
    for (int i = 0; i < logCount; i++) {
        printf("IP: %s, Timestamp: %s", logEntries[i].ipAddress, ctime(&logEntries[i].timestamp));
    }
}

int main() {
    char inputIp[16];
    while (1) {
        printf("Enter IP address (or 'exit' to quit): ");
        scanf("%15s", inputIp);

        if (strcmp(inputIp, "exit") == 0) {
            break;
        }

        recordLog(inputIp);
        displayLogs();
        checkForIntrusion(0, inputIp);
    }

    printf("Exiting the IDS...\n");
    return 0;
}