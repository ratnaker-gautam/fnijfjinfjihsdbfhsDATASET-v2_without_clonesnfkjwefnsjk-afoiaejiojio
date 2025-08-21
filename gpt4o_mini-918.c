//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/stat.h>
#include <signal.h>

#define MAX_LOG_ENTRIES 100
#define MAX_BUFFER 256

typedef struct {
    char timestamp[20];
    char logMessage[MAX_BUFFER];
} LogEntry;

LogEntry logs[MAX_LOG_ENTRIES];
int logCount = 0;

void log_event(const char* message) {
    if (logCount < MAX_LOG_ENTRIES) {
        time_t now = time(NULL);
        strftime(logs[logCount].timestamp, sizeof(logs[logCount].timestamp), "%Y-%m-%d %H:%M:%S", localtime(&now));
        strncpy(logs[logCount].logMessage, message, MAX_BUFFER - 1);
        logs[logCount].logMessage[MAX_BUFFER - 1] = '\0'; // Ensure null termination
        logCount++;
    } else {
        printf("Log limit reached! Cannot log more events.\n");
    }
}

void print_logs() {
    printf("--- Intrusion Detection Logs ---\n");
    for (int i = 0; i < logCount; i++) {
        printf("[%s] %s\n", logs[i].timestamp, logs[i].logMessage);
    }
    printf("-------------------------------\n");
}

void detect_intrusion(const char* filepath) {
    struct stat fileStat;
    
    if (stat(filepath, &fileStat) != 0) {
        log_event("File not found, potential intrusion detected.");
        return;
    }

    // Example checks for intrusion, e.g., check if file size has changed
    static off_t previousSize = 0;

    if (previousSize == 0) {
        previousSize = fileStat.st_size; // Initialize on first check
    } else if (previousSize != fileStat.st_size) {
        log_event("File size changed, potential tampering detected.");
        previousSize = fileStat.st_size; // Update the size after detection
    }
}

void signal_handler(int signum) {
    printf("Shutting down the Intrusion Detection System...\n");
    print_logs();
    exit(0);
}

int main() {
    signal(SIGINT, signal_handler); // Capture Ctrl+C to gracefully shut down

    const char* monitoredFile = "monitored_file.txt";
    
    // Simulate an intrusion detection system monitoring the file
    printf("Starting Intrusion Detection System...\n");
    log_event("Intrusion Detection System started.");

    while (1) {
        detect_intrusion(monitoredFile);
        sleep(5); // Check every 5 seconds
    }

    return 0;
}