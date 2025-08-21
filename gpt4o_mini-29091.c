//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LOG_LINES 1000
#define MAX_LOG_LENGTH 256

typedef struct {
    char timestamp[20];
    char logLevel[10];
    char message[MAX_LOG_LENGTH];
} LogEntry;

LogEntry logEntries[MAX_LOG_LINES];
int logCount = 0;

void readLogFile(const char *filename);
void printLogEntries();
void filterLogEntriesByLevel(const char *level);
void displayMenu();
void clearScreen();

int main() {
    const char *filename = "application.log";
    
    // Step 1: Read log entries from a file
    readLogFile(filename);

    // Step 2: Interactive menu
    int choice;
    do {
        clearScreen();
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printLogEntries();
                break;

            case 2:
                {
                    char level[10];
                    printf("Enter log level to filter (INFO, WARNING, ERROR): ");
                    scanf("%s", level);
                    filterLogEntriesByLevel(level);
                }
                break;

            case 3:
                printf("Exiting the program. Bye!\n");
                break;

            default:
                printf("Invalid choice. Please try again!\n");
        }

        // Pause the console to allow the user to read the output
        printf("\nPress Enter to continue...");
        while (getchar() != '\n'); // remove trailing newline from input buffer
        getchar(); // wait for the user to press Enter
    } while (choice != 3);

    return 0;
}

void readLogFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open log file");
        exit(EXIT_FAILURE);
    }

    while (fgets(logEntries[logCount].timestamp, sizeof(logEntries[logCount].timestamp), file) &&
           fgets(logEntries[logCount].logLevel, sizeof(logEntries[logCount].logLevel), file) &&
           fgets(logEntries[logCount].message, sizeof(logEntries[logCount].message), file)) {
        // Remove newline characters from strings
        logEntries[logCount].timestamp[strcspn(logEntries[logCount].timestamp, "\n")] = '\0';
        logEntries[logCount].logLevel[strcspn(logEntries[logCount].logLevel, "\n")] = '\0';
        logEntries[logCount].message[strcspn(logEntries[logCount].message, "\n")] = '\0';
        logCount++;
        if (logCount >= MAX_LOG_LINES) {
            break; // Limit reached
        }
    }

    fclose(file);
}

void printLogEntries() {
    printf("\n****** All Log Entries ******\n");
    for (int i = 0; i < logCount; i++) {
        printf("%s %s: %s\n", logEntries[i].timestamp, logEntries[i].logLevel, logEntries[i].message);
    }
    printf("****************************\n");
}

void filterLogEntriesByLevel(const char *level) {
    printf("\n****** Filtered Log Entries for %s ******\n", level);
    bool found = false;
    for (int i = 0; i < logCount; i++) {
        if (strcasecmp(logEntries[i].logLevel, level) == 0) {
            printf("%s %s: %s\n", logEntries[i].timestamp, logEntries[i].logLevel, logEntries[i].message);
            found = true;
        }
    }

    if (!found) {
        printf("No log entries found for the level: %s\n", level);
    }
    printf("********************************************\n");
}

void displayMenu() {
    printf("1. Display All Log Entries\n");
    printf("2. Filter Log Entries by Level\n");
    printf("3. Exit\n");
}

void clearScreen() {
    printf("\033[H\033[J"); // ANSI escape code to clear screen
}