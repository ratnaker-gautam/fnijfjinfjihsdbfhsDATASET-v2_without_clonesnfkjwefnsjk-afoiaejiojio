//Falcon-180B DATASET v1.0 Category: System event logger ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LOG_SIZE 1000
#define LOG_FILE "event.log"

typedef struct {
    time_t timestamp;
    char event[100];
} LogEntry;

FILE *logFile;
int logSize = 0;

void initLog() {
    logFile = fopen(LOG_FILE, "w");
    if (logFile == NULL) {
        printf("Error opening log file.\n");
        exit(1);
    }
    fprintf(logFile, "Event Logger Initialized\n");
    fclose(logFile);
}

void logEvent(char *event) {
    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    char timestamp[20];
    strftime(timestamp, 20, "%Y-%m-%d %H:%M:%S", tm);

    if (logSize >= MAX_LOG_SIZE) {
        printf("Log is full, oldest entry removed.\n");
        logSize--;
    }

    logFile = fopen(LOG_FILE, "a");
    if (logFile == NULL) {
        printf("Error opening log file.\n");
        exit(1);
    }

    fprintf(logFile, "%s - %s\n", timestamp, event);
    fclose(logFile);

    printf("Event logged: %s\n", event);
}

void viewLog() {
    logFile = fopen(LOG_FILE, "r");
    if (logFile == NULL) {
        printf("Error opening log file.\n");
        exit(1);
    }

    printf("Event Log:\n");
    char line[200];
    while (fgets(line, 200, logFile)!= NULL) {
        printf("%s", line);
    }

    fclose(logFile);
}

int main() {
    initLog();

    logEvent("Program started");

    int choice;
    do {
        printf("\nChoose an option:\n");
        printf("1. Log event\n");
        printf("2. View log\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char event[100];
                printf("Enter event: ");
                scanf("%s", event);
                logEvent(event);
                break;
            case 2:
                viewLog();
                break;
            case 3:
                printf("Goodbye, my love.\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 3);

    return 0;
}