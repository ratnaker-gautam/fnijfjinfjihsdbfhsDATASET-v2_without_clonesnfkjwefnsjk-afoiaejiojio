//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the maximum number of log entries
#define MAX_LOG_ENTRIES 1000

// Log structure to store the log message and timestamp
typedef struct {
    time_t timestamp;
    char message[256];
} LogEntry;

// Function to read log entries from a file
int readLogs(const char *filename, LogEntry *logs) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Unable to open log file");
        return -1;
    }

    int count = 0;
    while (count < MAX_LOG_ENTRIES && fgets(logs[count].message, sizeof(logs[count].message), file)) {
        logs[count].timestamp = time(NULL); // Store current time for simplicity
        count++;
    }

    fclose(file);
    return count;
}

// Function to write log entries to the file
int writeLogs(const char *filename, LogEntry *logs, int count) {
    FILE *file = fopen(filename, "a");
    if (file == NULL) {
        perror("Unable to open log file");
        return -1;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%ld: %s", logs[i].timestamp, logs[i].message);
    }

    fclose(file);
    return 0;
}

// Function to display log entries
void displayLogs(LogEntry *logs, int count) {
    printf("Log Entries:\n");
    for (int i = 0; i < count; i++) {
        char buffer[26];
        struct tm* tm_info = localtime(&(logs[i].timestamp));
        strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", tm_info);
        printf("[%s] %s", buffer, logs[i].message);
    }
}

// Main function to demonstrate log analysis and manipulation
int main() {
    LogEntry logs[MAX_LOG_ENTRIES];
    const char *logfile = "application.log";
    int logCount;

    // Read existing logs from the file
    if ((logCount = readLogs(logfile, logs)) < 0) {
        return EXIT_FAILURE;
    }

    // Display the existing logs
    displayLogs(logs, logCount);

    // New log entries to be added
    LogEntry newLogs[3] = {
        {time(NULL), "Error: Invalid user input\n"},
        {time(NULL), "Warning: Low disk space\n"},
        {time(NULL), "Info: System rebooted\n"}
    };

    // Write new log entries to the file
    if (writeLogs(logfile, newLogs, 3) < 0) {
        return EXIT_FAILURE;
    }

    // Read logs again after writing new entries
    if ((logCount = readLogs(logfile, logs)) < 0) {
        return EXIT_FAILURE;
    }

    // Display the updated logs
    displayLogs(logs, logCount);

    return EXIT_SUCCESS;
}