//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_LENGTH 1024
#define MAX_ENTRIES 100

typedef struct {
    time_t timestamp;
    char message[MAX_LOG_LENGTH];
} LogEntry;

void logEvent(LogEntry *log, int *entryCount, const char *message) {
    if (*entryCount < MAX_ENTRIES) {
        log[*entryCount].timestamp = time(NULL);
        strncpy(log[*entryCount].message, message, MAX_LOG_LENGTH - 1);
        log[*entryCount].message[MAX_LOG_LENGTH - 1] = '\0'; // Ensure null-termination
        (*entryCount)++;
    } else {
        printf("Log is full. Cannot log more events.\n");
    }
}

void displayLogs(LogEntry *log, int entryCount) {
    printf("\nLog Entries:\n");
    for (int i = 0; i < entryCount; i++) {
        char buffer[26];
        struct tm* tm_info;

        tm_info = localtime(&log[i].timestamp);
        strftime(buffer, 26, "%Y-%m-%d %H:%M:%S", tm_info);
        printf("[%s] %s\n", buffer, log[i].message);
    }
}

void filterLogs(LogEntry *log, int entryCount, const char *keyword) {
    printf("\nFiltered Log Entries (Keyword: %s):\n", keyword);
    for (int i = 0; i < entryCount; i++) {
        if (strstr(log[i].message, keyword) != NULL) {
            char buffer[26];
            struct tm* tm_info;

            tm_info = localtime(&log[i].timestamp);
            strftime(buffer, 26, "%Y-%m-%d %H:%M:%S", tm_info);
            printf("[%s] %s\n", buffer, log[i].message);
        }
    }
}

int main() {
    LogEntry log[MAX_ENTRIES];
    int entryCount = 0;

    logEvent(log, &entryCount, "System startup.");
    logEvent(log, &entryCount, "User logged in.");
    logEvent(log, &entryCount, "User performed action A.");
    logEvent(log, &entryCount, "User logged out.");
    logEvent(log, &entryCount, "System shutdown initiated.");

    displayLogs(log, entryCount);

    char keyword[MAX_LOG_LENGTH];
    printf("Enter keyword to filter logs: ");
    fgets(keyword, MAX_LOG_LENGTH, stdin);
    keyword[strcspn(keyword, "\n")] = 0; // Remove newline character

    filterLogs(log, entryCount, keyword);

    return 0;
}