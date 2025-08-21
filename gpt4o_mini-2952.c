//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LOG_SIZE 1024
#define MAX_LOG_ENTRIES 100
#define MAX_TIMESTAMP_LENGTH 20

// Structure to hold the log information
typedef struct {
    char timestamp[MAX_TIMESTAMP_LENGTH];
    char message[LOG_SIZE];
} LogEntry;

LogEntry logEntries[MAX_LOG_ENTRIES];
int logCount = 0;

// Function to get the current timestamp
void getCurrentTimestamp(char *buffer) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(buffer, MAX_TIMESTAMP_LENGTH, "%Y-%m-%d %H:%M:%S", t);
}

// Function to add a log entry
void addLogEntry(const char *message) {
    if (logCount < MAX_LOG_ENTRIES) {
        getCurrentTimestamp(logEntries[logCount].timestamp);
        strncpy(logEntries[logCount].message, message, LOG_SIZE);
        logCount++;
    } else {
        fprintf(stderr, "Log limit reached. Please clear the logs.\n");
    }
}

// Function to analyze logs and find keywords
void analyzeLogs(const char *keyword) {
    printf("----- Log Analysis for Keyword: %s -----\n", keyword);
    for (int i = 0; i < logCount; i++) {
        if (strstr(logEntries[i].message, keyword) != NULL) {
            printf("[%s] %s\n", logEntries[i].timestamp, logEntries[i].message);
        }
    }
}

// Function to display all log entries
void displayLogs() {
    printf("----- Displaying All Logs -----\n");
    for (int i = 0; i < logCount; i++) {
        printf("[%s] %s\n", logEntries[i].timestamp, logEntries[i].message);
    }
}

// Function to clear log entries
void clearLogs() {
    logCount = 0;
    printf("Logs cleared. Ready for a fresh start in the neon-lit world.\n");
}

// Function to simulate the cyberpunk environment
void cyberpunkStory() {
    printf("In the neon-drenched shadows of Neo-Tokyo, the unblinking eyes of the city watch over you...\n");
    
    addLogEntry("Hacker team is in position near Cybernetic Enhancement Facility.");
    addLogEntry("Security breach detected at Data Vault Alpha.");
    addLogEntry("Synthwave party at District 12: Don't miss it!");
    addLogEntry("Incoming signal from rogue AI: Do not engage.");
    addLogEntry("Night falls, the cyber skies blaze with electric hues.");
}

// Main function to run the log analysis
int main() {
    cyberpunkStory();

    int choice;
    char keyword[LOG_SIZE];

    while (1) {
        printf("\n--- Cyberpunk Log Analysis ---\n");
        printf("1. Display All Logs\n");
        printf("2. Analyze Logs for a Keyword\n");
        printf("3. Clear Logs\n");
        printf("4. Exit\n");
        printf("Choose an option (1-4): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayLogs();
                break;
            case 2:
                printf("Enter the keyword to analyze: ");
                scanf("%s", keyword);
                analyzeLogs(keyword);
                break;
            case 3:
                clearLogs();
                break;
            case 4:
                printf("Logging out of the matrix... Goodbye, runner.\n");
                exit(0);
            default:
                printf("Invalid option. Choose wisely, cybernaut.\n");
        }
    }

    return 0;
}