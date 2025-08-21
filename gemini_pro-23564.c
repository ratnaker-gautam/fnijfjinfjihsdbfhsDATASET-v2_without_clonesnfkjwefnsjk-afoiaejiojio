//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Our very own Log Entry structure
typedef struct LogEntry {
    char timestamp[20];
    char level[10];
    char message[100];
} LogEntry;

// Let's get our logs in order with this beauty
int compareLogs(const void *a, const void *b) {
    LogEntry *logA = (LogEntry *)a;
    LogEntry *logB = (LogEntry *)b;

    return strcmp(logA->timestamp, logB->timestamp);
}

// Time to bring the logs to life!
int main() {
    // Open up our log file. Don't you worry, it's imaginary!
    FILE *logFile = fopen("imaginary_log.txt", "r");
    if (logFile == NULL) {
        printf("Alas, our imaginary log file couldn't be found!\n");
        return 1;
    }

    // Let's count the number of logs. Curiosity, anyone?
    int logCount = 0;
    char line[100];
    while (fgets(line, 100, logFile) != NULL) {
        logCount++;
    }
    printf("Our imaginary log file has %d captivating entries!\n", logCount);
    rewind(logFile); // Back to the beginning of the log

    // Create an array of LogEntry structures. Room for everyone!
    LogEntry logs[logCount];

    // Parse the logs one by one. Can't miss a single detail!
    int i = 0;
    char *result;
    while (fgets(line, 100, logFile) != NULL) {
        result = strtok(line, " "); // Timestamp, please step forward!
        strcpy(logs[i].timestamp, result);
        result = strtok(NULL, " "); // Level, take a bow!
        strcpy(logs[i].level, result);
        result = strtok(NULL, "\n"); // Message, the grand finale!
        strcpy(logs[i].message, result);
        i++;
    }
    fclose(logFile); // Mission accomplished! Time to close the file.

    // Let's sort our logs. Order is everything, right?
    qsort(logs, logCount, sizeof(LogEntry), compareLogs);

    // Time to introduce our star performers!
    printf("\n\nDrumroll, please! Our meticulously sorted logs:\n");
    for (i = 0; i < logCount; i++) {
        printf("%s %s: %s\n", logs[i].timestamp, logs[i].level, logs[i].message);
    }

    return 0; // Exit stage right with style!
}