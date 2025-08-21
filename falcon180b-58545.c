//Falcon-180B DATASET v1.0 Category: System event logger ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LOG_SIZE 1000
#define MAX_LOG_ENTRIES 1000
#define MAX_ENTRY_LENGTH 1000
#define LOG_FILE "log.txt"

typedef struct {
    time_t timestamp;
    char event[MAX_ENTRY_LENGTH];
} LogEntry;

FILE *logFile;
LogEntry logEntries[MAX_LOG_ENTRIES];
int logIndex;

void initLog() {
    logFile = fopen(LOG_FILE, "w");
    if (logFile == NULL) {
        printf("Error: Could not create log file.\n");
        exit(1);
    }
    logIndex = 0;
}

void logEvent(char *event) {
    time_t now = time(NULL);
    strftime(event, MAX_ENTRY_LENGTH, "%Y-%m-%d %H:%M:%S", localtime(&now));
    strcat(event, " - ");
    strcat(event, event);
    fprintf(logFile, "%s\n", event);
    if (logIndex >= MAX_LOG_ENTRIES - 1) {
        logIndex = 0;
    } else {
        logIndex++;
    }
    fflush(logFile);
}

void closeLog() {
    fclose(logFile);
}

void printLog() {
    if (logIndex == 0) {
        printf("Log is empty.\n");
        return;
    }
    printf("Log:\n");
    for (int i = 0; i < logIndex; i++) {
        LogEntry entry = logEntries[i];
        printf("%s\n", entry.event);
    }
}

int main() {
    initLog();
    logEvent("Program started.");

    int choice;
    char input[MAX_ENTRY_LENGTH];
    while (1) {
        printf("Enter your choice:\n1. Log event\n2. Print log\n3. Exit\n");
        scanf("%s", input);
        if (strcmp(input, "1") == 0) {
            printf("Enter event to log:\n");
            scanf("%s", input);
            logEvent(input);
        } else if (strcmp(input, "2") == 0) {
            printLog();
        } else if (strcmp(input, "3") == 0) {
            closeLog();
            exit(0);
        } else {
            printf("Invalid choice.\n");
        }
    }
    return 0;
}