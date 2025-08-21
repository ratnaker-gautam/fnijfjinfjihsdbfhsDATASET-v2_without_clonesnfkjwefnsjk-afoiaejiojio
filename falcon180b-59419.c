//Falcon-180B DATASET v1.0 Category: System event logger ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define LOG_FILE_NAME "event_log.txt"
#define MAX_LOG_ENTRIES 100
#define MAX_LOG_ENTRY_LENGTH 1024

typedef struct {
    char message[MAX_LOG_ENTRY_LENGTH];
    time_t timestamp;
} LogEntry;

LogEntry log[MAX_LOG_ENTRIES];
int logIndex = 0;

void logEvent(char* message) {
    struct tm tm;
    time_t now = time(NULL);
    localtime_r(&now, &tm);
    strftime(&message[strlen(message)], MAX_LOG_ENTRY_LENGTH - strlen(message), " %Y-%m-%d %H:%M:%S", &tm);
    strncat(message, "\n", MAX_LOG_ENTRY_LENGTH - strlen(message) - 1);
    if (logIndex >= MAX_LOG_ENTRIES) {
        logIndex = 0;
    }
    strncpy(log[logIndex].message, message, MAX_LOG_ENTRY_LENGTH);
    log[logIndex].timestamp = now;
    logIndex++;
}

void printLog() {
    FILE* logFile;
    logFile = fopen(LOG_FILE_NAME, "w");
    if (logFile == NULL) {
        printf("Error: could not open log file.\n");
        return;
    }
    for (int i = 0; i < logIndex; i++) {
        fprintf(logFile, "%s", log[i].message);
    }
    fclose(logFile);
}

int main() {
    srand(time(NULL));
    int surrealismLevel = rand() % 11;
    printf("Surrealism level: %d\n", surrealismLevel);

    for (int i = 0; i < surrealismLevel; i++) {
        char message[MAX_LOG_ENTRY_LENGTH];
        sprintf(message, "A %s %s gracefully.", rand() % 2? "herd of" : "flock of", rand() % 2? "elephants" : "butterflies");
        logEvent(message);
    }

    printLog();

    return 0;
}