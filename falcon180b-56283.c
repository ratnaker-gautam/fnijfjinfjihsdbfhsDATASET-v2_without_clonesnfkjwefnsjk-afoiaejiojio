//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LINE_LENGTH 512

typedef struct {
    char ip[16];
    char date[32];
    char request[MAX_LINE_LENGTH];
} LogEntry;

int log_entries = 0;
LogEntry log[MAX_LOG_ENTRIES];

void addLogEntry(const char* entry) {
    if (log_entries >= MAX_LOG_ENTRIES) {
        printf("Log is full. Discarding entry: %s\n", entry);
        return;
    }

    char* ip = strtok(entry, " ");
    char* date = strtok(NULL, " ");
    char* request = strtok(NULL, " ");

    strncpy(log[log_entries].ip, ip, 16);
    strncpy(log[log_entries].date, date, 32);
    strncpy(log[log_entries].request, request, MAX_LINE_LENGTH);

    log_entries++;
}

void printLog() {
    if (log_entries == 0) {
        printf("Log is empty.\n");
        return;
    }

    printf("Log:\n");
    printf("IP\tDate\tRequest\n");

    for (int i = 0; i < log_entries; i++) {
        printf("%s\t%s\t%s\n", log[i].ip, log[i].date, log[i].request);
    }
}

int main() {
    FILE* logFile = fopen("log.txt", "r");

    if (logFile == NULL) {
        printf("Error opening log file.\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH];

    while (fgets(line, MAX_LINE_LENGTH, logFile)!= NULL) {
        addLogEntry(line);
    }

    fclose(logFile);

    printLog();

    return 0;
}