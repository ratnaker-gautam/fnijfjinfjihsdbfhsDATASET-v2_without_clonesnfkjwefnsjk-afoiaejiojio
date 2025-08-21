//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define LOG_FILE "/var/log/auth.log"
#define TEMP_FILE "temp_log.txt"
#define MAX_ENTRIES 100
#define SLEEP_TIME 5

typedef struct {
    char timestamp[20];
    char username[30];
    char action[50];
} LogEntry;

LogEntry logEntries[MAX_ENTRIES];
int logCount = 0;

// Function to read the log file
void readLogFile() {
    FILE *file = fopen(LOG_FILE, "r");
    if (file == NULL) {
        perror("Unable to open log file");
        exit(EXIT_FAILURE);
    }

    char line[256];
    while (fgets(line, sizeof(line), file)) {
        // Only interested in lines with "failed" or "success"
        if (strstr(line, "failed") || strstr(line, "success")) {
            sscanf(line, "%19s %*s %*s %29s %49[^\n]", logEntries[logCount].timestamp, logEntries[logCount].username, logEntries[logCount].action);
            logCount++;
            if (logCount >= MAX_ENTRIES) {
                break; // Limit to MAX_ENTRIES
            }
        }
    }
    fclose(file);
}

// Function to log malicious actions
void logMaliciousAction(const char* username, const char* action) {
    FILE *file = fopen(TEMP_FILE, "a");
    if (file != NULL) {
        fprintf(file, "Malicious Activity Detected: User: %s, Action: %s\n", username, action);
        fclose(file);
    } else {
        perror("Unable to write to temp log");
    }
}

// Function to check the log entries for suspicious activity
void checkForIntrusions() {
    for (int i = 0; i < logCount; i++) {
        if (strstr(logEntries[i].action, "failed") != NULL) {
            logMaliciousAction(logEntries[i].username, logEntries[i].action);
        }
    }
}

// Function to display detected intrusions
void displayMaliciousLogs() {
    FILE *file = fopen(TEMP_FILE, "r");
    if (file == NULL) {
        return;
    }

    char line[256];
    printf("------ Detected Intrusions ------\n");
    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
    }
    fclose(file);
}

int main() {
    while (1) {
        logCount = 0; // Reset log count
        readLogFile(); // Read the log file
        checkForIntrusions(); // Check for intrusions
        displayMaliciousLogs(); // Display detected intrusions
        
        sleep(SLEEP_TIME); // Wait before checking again
    }

    return 0;
}