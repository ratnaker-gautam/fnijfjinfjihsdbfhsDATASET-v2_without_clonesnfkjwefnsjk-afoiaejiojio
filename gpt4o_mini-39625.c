//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <signal.h>

#define MAX_LOG_ENTRIES 100
#define BUFFER_SIZE 256

typedef struct LogEntry {
    char timestamp[20];
    char source[50];
    char action[50];
} LogEntry;

LogEntry logEntries[MAX_LOG_ENTRIES];
int logCount = 0;

// Function to get the current timestamp
void get_current_time(char *buffer) {
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(buffer, 20, "%Y-%m-%d %H:%M:%S", tm_info);
}

// Function to log an intrusion attempt or action
void log_intrusion(const char *source, const char *action) {
    if (logCount >= MAX_LOG_ENTRIES) {
        printf("Log is full. Please check the logs.\n");
        return;
    }
    get_current_time(logEntries[logCount].timestamp);
    snprintf(logEntries[logCount].source, sizeof(logEntries[logCount].source), "%s", source);
    snprintf(logEntries[logCount].action, sizeof(logEntries[logCount].action), "%s", action);
    logCount++;
    printf("Logged: %s | Source: %s | Action: %s\n", logEntries[logCount - 1].timestamp, source, action);
}

// Mock function to simulate detection of intrusion
void simulate_intrusion_detection() {
    char *sources[] = {
        "192.168.1.10",
        "192.168.1.20",
        "10.0.0.1",
        "172.16.0.5",
        "Unauthorized Access",
        "Malicious Script"
    };
    char *actions[] = {
        "Access Denied",
        "Port Scan Detected",
        "Brute Force Attack",
        "SQL Injection Attempt",
        "File Modification Attempt",
        "Unauthorized File Access Attempt"
    };
    
    for (int i = 0; i < 5; i++) {
        int srcIndex = rand() % 6; // Randomly select a source
        int actIndex = rand() % 6; // Randomly select an action
        log_intrusion(sources[srcIndex], actions[actIndex]);
        sleep(1); // Sleep to simulate time delay for detection
    }
}

// Function to display all logged entries
void display_logs() {
    printf("\n--- Intrusion Detection Logs ---\n");
    for (int i = 0; i < logCount; i++) {
        printf("Timestamp: %s | Source: %s | Action: %s\n",
            logEntries[i].timestamp, logEntries[i].source, logEntries[i].action);
    }
    printf("----- End of Logs -----\n");
}

// Main function
int main() {
    printf("Welcome to the C Intrusion Detection System!\n");
    printf("Simulating intrusion detection...\n");
    
    // Seed random number generator
    srand(time(NULL));

    simulate_intrusion_detection();
    
    // Display the logs
    display_logs();

    return 0;
}