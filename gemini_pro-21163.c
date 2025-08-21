//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Custom data structures for holding log entries and timestamps
typedef struct {
    char *timestamp;
    char *message;
} LogEntry;

typedef struct {
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;
} Timestamp;

// Function to parse a timestamp from a string
Timestamp parseTimestamp(char *timestamp) {
    Timestamp ts;
    sscanf(timestamp, "%d-%d-%d %d:%d:%d", &ts.year, &ts.month, &ts.day, &ts.hour, &ts.minute, &ts.second);
    return ts;
}

// Function to compare two timestamps
int compareTimestamps(Timestamp ts1, Timestamp ts2) {
    if (ts1.year != ts2.year) {
        return ts1.year - ts2.year;
    } else if (ts1.month != ts2.month) {
        return ts1.month - ts2.month;
    } else if (ts1.day != ts2.day) {
        return ts1.day - ts2.day;
    } else if (ts1.hour != ts2.hour) {
        return ts1.hour - ts2.hour;
    } else if (ts1.minute != ts2.minute) {
        return ts1.minute - ts2.minute;
    } else {
        return ts1.second - ts2.second;
    }
}

// Function to read log entries from a file
LogEntry *readLogEntries(char *filename, int *numEntries) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening log file");
        exit(1);
    }

    // Count the number of lines in the file
    int numLines = 0;
    char line[1024];
    while (fgets(line, 1024, fp) != NULL) {
        numLines++;
    }
    fclose(fp);

    // Allocate memory for the log entries
    LogEntry *logEntries = malloc(numLines * sizeof(LogEntry));
    if (logEntries == NULL) {
        perror("Error allocating memory for log entries");
        exit(1);
    }

    // Read the log entries from the file
    fp = fopen(filename, "r");
    int i = 0;
    while (fgets(line, 1024, fp) != NULL) {
        // Parse the timestamp and message
        char *timestamp = strtok(line, " ");
        char *message = strtok(NULL, "\n");

        // Store the log entry
        logEntries[i].timestamp = strdup(timestamp);
        logEntries[i].message = strdup(message);

        i++;
    }
    fclose(fp);

    // Set the number of entries
    *numEntries = numLines;

    // Return the log entries
    return logEntries;
}

// Function to print log entries
void printLogEntries(LogEntry *logEntries, int numEntries) {
    for (int i = 0; i < numEntries; i++) {
        printf("%s %s\n", logEntries[i].timestamp, logEntries[i].message);
    }
}

// Function to filter log entries by timestamp
LogEntry *filterLogEntriesByTimestamp(LogEntry *logEntries, int numEntries, Timestamp start, Timestamp end) {
    // Allocate memory for the filtered log entries
    LogEntry *filteredLogEntries = malloc(numEntries * sizeof(LogEntry));
    if (filteredLogEntries == NULL) {
        perror("Error allocating memory for filtered log entries");
        exit(1);
    }

    // Copy the log entries that fall within the specified timestamp range
    int numFilteredEntries = 0;
    for (int i = 0; i < numEntries; i++) {
        Timestamp ts = parseTimestamp(logEntries[i].timestamp);
        if (compareTimestamps(ts, start) >= 0 && compareTimestamps(ts, end) <= 0) {
            filteredLogEntries[numFilteredEntries] = logEntries[i];
            numFilteredEntries++;
        }
    }

    // Set the number of filtered entries
    numFilteredEntries = numFilteredEntries;

    // Return the filtered log entries
    return filteredLogEntries;
}

// Function to free the memory allocated for log entries
void freeLogEntries(LogEntry *logEntries, int numEntries) {
    for (int i = 0; i < numEntries; i++) {
        free(logEntries[i].timestamp);
        free(logEntries[i].message);
    }
    free(logEntries);
}

int main() {
    // Read the log entries from the file
    int numEntries;
    LogEntry *logEntries = readLogEntries("log.txt", &numEntries);

    // Print the log entries
    
    printf("Full Log:\n");
    printLogEntries(logEntries, numEntries);

    // Filter the log entries by timestamp
    Timestamp start = parseTimestamp("2023-01-01 00:00:00");
    Timestamp end = parseTimestamp("2023-01-01 23:59:59");

    LogEntry *filteredLogEntries = filterLogEntriesByTimestamp(logEntries, numEntries, start, end);

    // Print the filtered log entries
    printf("\nFiltered Log:\n");
    printLogEntries(filteredLogEntries, numEntries);

    // Free the memory allocated for log entries
    freeLogEntries(logEntries, numEntries);
    freeLogEntries(filteredLogEntries, numEntries);

    return 0;
}