//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_LOGS 1000
#define LOG_SIZE 256
#define ALERT_THRESHOLD 5

typedef struct {
    char timestamp[20];
    char ip[16];
    char action[LOG_SIZE];
} LogEntry;

typedef struct {
    LogEntry logs[MAX_LOGS];
    int count;
} LogDatabase;

LogDatabase logDatabase;

void initializeLogDatabase() {
    logDatabase.count = 0;
}

void logAction(const char* ip, const char* action) {
    if (logDatabase.count < MAX_LOGS) {
        time_t now = time(NULL);
        struct tm *tm_info = localtime(&now);
        
        strftime(logDatabase.logs[logDatabase.count].timestamp, 20, "%Y-%m-%d %H:%M:%S", tm_info);
        strncpy(logDatabase.logs[logDatabase.count].ip, ip, 16);
        strncpy(logDatabase.logs[logDatabase.count].action, action, LOG_SIZE);
        logDatabase.count++;
    }
}

void printLogs() {
    printf("System Intrusion Logs:\n");
    printf("-------------------------------------------------\n");
    for (int i = 0; i < logDatabase.count; i++) {
        printf("[%s] [%s] %s\n", logDatabase.logs[i].timestamp, logDatabase.logs[i].ip, logDatabase.logs[i].action);
    }
    printf("-------------------------------------------------\n");
}

void checkForIntrusions() {
    int ipCount[256] = {0};
    for (int i = 0; i < logDatabase.count; i++) {
        unsigned int ipNum = inet_addr(logDatabase.logs[i].ip);
        ipCount[ipNum % 256]++;
    }

    printf("Checking for Intrusions...\n");
    for (int i = 0; i < 256; i++) {
        if (ipCount[i] > ALERT_THRESHOLD) {
            printf("ALERT: IP %u has triggered %d actions! Potential Intrusion Detected!\n", i, ipCount[i]);
        }
    }
}

int main() {
    initializeLogDatabase();

    logAction("192.168.1.10", "Login attempt");
    logAction("192.168.1.10", "Password attempt failed");
    logAction("192.168.1.10", "Login attempt");
    logAction("192.168.1.100", "Login attempt");
    logAction("192.168.1.100", "Password attempt failed");
    logAction("192.168.1.100", "Password attempt failed");
    logAction("192.168.1.100", "Password attempt failed");
    logAction("192.168.1.100", "Suspicious activity detected");
    logAction("192.168.1.100", "Suspicious activity detected");
    logAction("192.168.1.100", "Login attempt");
    logAction("192.168.1.100", "Suspicious activity detected");

    printLogs();
    checkForIntrusions();

    return 0;
}