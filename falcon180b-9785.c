//Falcon-180B DATASET v1.0 Category: System event logger ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LOG_SIZE 1000
#define LOG_FILE "event_log.txt"

typedef struct {
    char event[100];
    time_t timestamp;
} LogEntry;

FILE *logFile;
int logSize = 0;

void initLog() {
    logFile = fopen(LOG_FILE, "a+");
    if (logFile == NULL) {
        printf("Error opening log file.\n");
        exit(1);
    }
}

void logEvent(char *event) {
    if (logSize >= MAX_LOG_SIZE) {
        printf("Log is full. Cannot add more events.\n");
        return;
    }

    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    char timestamp[20];
    strftime(timestamp, 20, "%Y-%m-%d %H:%M:%S", tm);

    LogEntry entry = {
       .event = event,
       .timestamp = now
    };

    fprintf(logFile, "%s - %s\n", timestamp, event);
    logSize++;
}

void printLog() {
    if (logSize == 0) {
        printf("Log is empty.\n");
        return;
    }

    rewind(logFile);
    char line[200];
    while (fgets(line, sizeof(line), logFile)!= NULL) {
        printf("%s", line);
    }
}

int main() {
    initLog();

    logEvent("Program started");

    int choice;
    do {
        printf("\nChoose an option:\n");
        printf("1. Log event\n");
        printf("2. Print log\n");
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
                printLog();
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 3);

    fclose(logFile);
    return 0;
}