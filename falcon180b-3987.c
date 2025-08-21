//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_SIZE 1000
#define MAX_LINE_LENGTH 100

typedef struct {
    char ip[16];
    char method[10];
    char url[100];
    int status_code;
} LogEntry;

int parseLogLine(char *line, LogEntry *entry) {
    char *token;
    int i = 0;

    token = strtok(line, " ");
    if (token == NULL) {
        return 0;
    }
    strcpy(entry->ip, token);

    token = strtok(NULL, " ");
    if (token == NULL) {
        return 0;
    }
    strcpy(entry->method, token);

    token = strtok(NULL, " ");
    if (token == NULL) {
        return 0;
    }
    strcpy(entry->url, token);

    token = strtok(NULL, " ");
    if (token == NULL) {
        return 0;
    }
    entry->status_code = atoi(token);

    return 1;
}

int compareLogEntries(const void *a, const void *b) {
    const LogEntry *entryA = a;
    const LogEntry *entryB = b;

    if (entryA->status_code > entryB->status_code) {
        return -1;
    } else if (entryA->status_code < entryB->status_code) {
        return 1;
    } else {
        return 0;
    }
}

void printLogEntry(LogEntry entry) {
    printf("%-15s %-10s %s %d\n", entry.ip, entry.method, entry.url, entry.status_code);
}

int main() {
    FILE *logFile;
    char line[MAX_LINE_LENGTH];
    LogEntry logEntries[MAX_LOG_SIZE];
    int numEntries = 0;

    logFile = fopen("access.log", "r");
    if (logFile == NULL) {
        printf("Error opening log file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, logFile)!= NULL) {
        if (parseLogLine(line, &logEntries[numEntries])) {
            numEntries++;
        }
        if (numEntries >= MAX_LOG_SIZE) {
            break;
        }
    }

    fclose(logFile);

    qsort(logEntries, numEntries, sizeof(LogEntry), compareLogEntries);

    printf("IP Address\tMethod\tURL\tStatus Code\n");
    for (int i = 0; i < numEntries; i++) {
        printLogEntry(logEntries[i]);
    }

    return 0;
}