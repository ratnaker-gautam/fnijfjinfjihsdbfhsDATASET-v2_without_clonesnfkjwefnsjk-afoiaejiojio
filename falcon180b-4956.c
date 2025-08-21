//Falcon-180B DATASET v1.0 Category: System event logger ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LOG_ENTRIES 100
#define LOG_ENTRY_SIZE 80

typedef struct {
    char message[LOG_ENTRY_SIZE];
    time_t timestamp;
} LogEntry;

void log_event(char* message) {
    FILE* logFile = fopen("event_log.txt", "a");

    if (logFile == NULL) {
        printf("Unable to open log file.\n");
        return;
    }

    time_t currentTime = time(NULL);
    struct tm* currentTimeStruct = localtime(&currentTime);
    char timestampString[20];
    strftime(timestampString, 20, "%Y-%m-%d %H:%M:%S", currentTimeStruct);

    fprintf(logFile, "%s: %s\n", timestampString, message);

    fclose(logFile);
}

int main() {
    setbuf(stdout, NULL);

    char inputBuffer[LOG_ENTRY_SIZE];
    LogEntry logEntries[MAX_LOG_ENTRIES];
    int numLogEntries = 0;

    while (1) {
        printf("Enter an event to log (or type 'view' to view the log):\n");
        fgets(inputBuffer, LOG_ENTRY_SIZE, stdin);

        if (strcmp(inputBuffer, "view") == 0) {
            printf("Log:\n");
            FILE* logFile = fopen("event_log.txt", "r");

            if (logFile == NULL) {
                printf("Log file is empty.\n");
            } else {
                char logEntryBuffer[LOG_ENTRY_SIZE];

                while (fgets(logEntryBuffer, LOG_ENTRY_SIZE, logFile)!= NULL) {
                    printf("%s", logEntryBuffer);
                }

                fclose(logFile);
            }
        } else {
            log_event(inputBuffer);

            if (numLogEntries >= MAX_LOG_ENTRIES) {
                printf("Log is full. Oldest entry will be overwritten.\n");
                numLogEntries = MAX_LOG_ENTRIES - 1;
            }

            strcpy(logEntries[numLogEntries].message, inputBuffer);
            logEntries[numLogEntries].timestamp = time(NULL);
            numLogEntries++;
        }
    }

    return 0;
}