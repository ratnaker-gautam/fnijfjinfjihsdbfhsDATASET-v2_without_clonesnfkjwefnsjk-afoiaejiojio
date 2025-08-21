//Falcon-180B DATASET v1.0 Category: System event logger ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LOG_SIZE 1000
#define LOG_FILE "event_log.txt"

typedef struct {
    char message[100];
    time_t timestamp;
} LogEntry;

FILE *logFile;
int logIndex = 0;

void initLog() {
    logFile = fopen(LOG_FILE, "w");
    if (logFile == NULL) {
        printf("Error: Could not open log file.\n");
        exit(1);
    }
}

void logEvent(char *message) {
    LogEntry entry;
    strcpy(entry.message, message);
    time(&entry.timestamp);

    if (logIndex >= MAX_LOG_SIZE) {
        fclose(logFile);
        logFile = fopen(LOG_FILE, "w");
        logIndex = 0;
    }

    fprintf(logFile, "%s - %s\n", ctime(&entry.timestamp), entry.message);
    logIndex++;
}

void closeLog() {
    fclose(logFile);
}

int main() {
    initLog();

    logEvent("Program started");

    int choice;
    do {
        printf("Enter your choice:\n");
        printf("1. Log an event\n");
        printf("2. View log\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char message[100];
                printf("Enter message: ");
                scanf("%s", message);
                logEvent(message);
                break;
            case 2:
                system("type event_log.txt");
                break;
            case 3:
                closeLog();
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    } while (1);

    return 0;
}