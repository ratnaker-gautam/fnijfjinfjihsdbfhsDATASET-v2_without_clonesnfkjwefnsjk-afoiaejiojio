//Falcon-180B DATASET v1.0 Category: System event logger ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_SIZE 1000
#define LOG_FILE "event_log.txt"

typedef struct {
    char type[50];
    char message[200];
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

void logEvent(char *type, char *message) {
    LogEntry entry;
    strcpy(entry.type, type);
    strcpy(entry.message, message);
    time(&entry.timestamp);

    if (logIndex >= MAX_LOG_SIZE) {
        fclose(logFile);
        logFile = fopen(LOG_FILE, "a");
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

    logEvent("INFO", "Program started.");

    int choice;
    do {
        printf("\nChoose an option:\n");
        printf("1. Log an event\n");
        printf("2. View log\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char type[50];
                char message[200];
                printf("Enter event type (e.g. INFO, WARNING, ERROR): ");
                scanf("%s", type);
                printf("Enter event message: ");
                scanf("%s", message);
                logEvent(type, message);
                break;
            case 2:
                system("cat " LOG_FILE);
                break;
            case 3:
                closeLog();
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 3);

    return 0;
}