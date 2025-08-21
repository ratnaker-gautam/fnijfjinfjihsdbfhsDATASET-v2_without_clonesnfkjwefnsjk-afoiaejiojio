//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_LOGS 1000
#define LOG_ENTRY_SIZE 256

typedef struct {
    char timestamp[20];
    char level[10];
    char message[LOG_ENTRY_SIZE];
} LogEntry;

LogEntry logEntries[MAX_LOGS];
int logCount = 0;

// Function prototypes
void readLogs(const char *filename);
void parseLogLine(const char *line, LogEntry *entry);
void displayLogs();
void searchLogs(const char *keyword);
void paranoiaCheck();

int main() {
    char filename[100];
    char command[100];
    
    printf("Enter the log file to analyze (full path): ");
    fgets(filename, sizeof(filename), stdin);
    filename[strcspn(filename, "\n")] = 0; // Remove newline

    readLogs(filename);

    while (1) {
        printf("\nParanoid Log Analysis System\n");
        printf("1. Display Logs\n");
        printf("2. Search Logs\n");
        printf("3. Paranoia Check\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        fgets(command, sizeof(command), stdin);
        int option = atoi(command);
        
        switch (option) {
            case 1:
                displayLogs();
                break;
            case 2:
                printf("Enter keyword to search: ");
                fgets(command, sizeof(command), stdin);
                command[strcspn(command, "\n")] = 0; // Remove newline
                searchLogs(command);
                break;
            case 3:
                paranoiaCheck();
                break;
            case 4:
                printf("Exiting the paranoia...\n");
                return 0;
            default:
                printf("Invalid option! Please try again.\n");
        }
    }

    return 0;
}

void readLogs(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open log file");
        exit(EXIT_FAILURE);
    }

    char line[LOG_ENTRY_SIZE * 2]; // Double-size to accommodate for larger lines
    while (fgets(line, sizeof(line), file) && logCount < MAX_LOGS) {
        parseLogLine(line, &logEntries[logCount]);
        logCount++;
    }

    fclose(file);
}

void parseLogLine(const char *line, LogEntry *entry) {
    // Simple parsing assuming the format: [TIMESTAMP] [LEVEL] [MESSAGE]
    sscanf(line, "[%19[^]]] [%9[^]]]: %255[^\n]", entry->timestamp, entry->level, entry->message);
}

void displayLogs() {
    printf("\nDisplaying logs (%d entries):\n", logCount);
    for (int i = 0; i < logCount; i++) {
        printf("[%s] [%s]: %s\n", logEntries[i].timestamp, logEntries[i].level, logEntries[i].message);
    }
}

void searchLogs(const char *keyword) {
    printf("\nSearching for keyword: %s\n", keyword);
    int found = 0;
    for (int i = 0; i < logCount; i++) {
        if (strstr(logEntries[i].message, keyword) != NULL) {
            printf("[%s] [%s]: %s\n", logEntries[i].timestamp, logEntries[i].level, logEntries[i].message);
            found = 1;
        }
    }
    if (!found) {
        printf("No entries found containing the keyword '%s'.\n", keyword);
    }
}

void paranoiaCheck() {
    printf("\nPerforming paranoia check...\n");
    for (int i = 0; i < logCount; i++) {
        if (strcmp(logEntries[i].level, "ERROR") == 0) {
            printf("ALERT! Critical error detected!\n");
            printf("Details: [%s] [%s]: %s\n", logEntries[i].timestamp, logEntries[i].level, logEntries[i].message);
        }
    }

    // Randomly suggest social distancing
    srand(time(NULL));
    if (rand() % 2 == 0) {
        printf("Remember to stay safe and practice social distancing!\n");
    }
}