//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>

#define MAX_LOG_SIZE 1024
#define MAX_ENTRY_COUNT 100
#define LOG_FILENAME "intrusion_log.txt"

typedef struct {
    time_t timestamp;
    char ip_address[16];
    char action[32];
    char description[64];
} LogEntry;

LogEntry logEntries[MAX_ENTRY_COUNT];
int entryCount = 0;

void logEvent(const char *ip_address, const char *action, const char *description) {
    if (entryCount < MAX_ENTRY_COUNT) {
        logEntries[entryCount].timestamp = time(NULL);
        strncpy(logEntries[entryCount].ip_address, ip_address, sizeof(logEntries[entryCount].ip_address) - 1);
        strncpy(logEntries[entryCount].action, action, sizeof(logEntries[entryCount].action) - 1);
        strncpy(logEntries[entryCount].description, description, sizeof(logEntries[entryCount].description) - 1);
        entryCount++;
    } else {
        printf("Log is full!\n");
    }
}

void writeLogToFile() {
    FILE *file = fopen(LOG_FILENAME, "a");
    if (file != NULL) {
        for (int i = 0; i < entryCount; i++) {
            fprintf(file, "[%ld] IP: %s | Action: %s | Description: %s\n",
                    logEntries[i].timestamp, logEntries[i].ip_address,
                    logEntries[i].action, logEntries[i].description);
        }
        fclose(file);
    } else {
        printf("Error opening log file!\n");
    }
}

void signalHandler(int signum) {
    printf("Received signal %d, writing logs to file...\n", signum);
    writeLogToFile();
    exit(0);
}

void simulateIntrusion() {
    char *testIP = "192.168.1.100";
    
    // Simulate various types of intrusion actions
    logEvent(testIP, "PORT_SCAN", "Detected port scanning attempt.");
    sleep(1);
    logEvent(testIP, "INVALID_LOGIN", "Failed login attempt detected.");
    sleep(1);
    logEvent(testIP, "SQL_INJECTION", "Potential SQL injection attempt.");
    sleep(1);
    logEvent(testIP, "DDoS", "Detected DDoS attack.");
}

void printLogs() {
    for (int i = 0; i < entryCount; i++) {
        printf("Log[%d]: [%ld] IP: %s | Action: %s | Description: %s\n",
               i, logEntries[i].timestamp, logEntries[i].ip_address,
               logEntries[i].action, logEntries[i].description);
    }
}

int main() {
    signal(SIGINT, signalHandler); // Handle Ctrl+C to gracefully exit
    signal(SIGTERM, signalHandler); // Handle termination signal

    printf("Starting Intrusion Detection System...\n");

    // Simulate some intrusion events
    simulateIntrusion();

    // Print the logs to the console
    printLogs();

    // Writing logs to file on normal exit
    writeLogToFile();

    printf("Exiting cleanly...\n");
    return 0;
}