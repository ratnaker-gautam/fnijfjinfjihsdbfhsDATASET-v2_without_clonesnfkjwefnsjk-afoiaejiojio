//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_SIZE 256
#define LOG_FILE "app_log.txt"

// Structure to hold log entries
typedef struct {
    time_t timestamp;
    char logLevel[10];
    char message[MAX_LOG_SIZE];
} LogEntry;

// Function to get the current timestamp
void getCurrentTime(char *buf, size_t size) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(buf, size, "%Y-%m-%d %H:%M:%S", t);
}

// Function to write a log entry to the log file
void writeLog(const char *logLevel, const char *message) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        perror("Could not open log file");
        return;
    }

    char timestamp[20];
    getCurrentTime(timestamp, sizeof(timestamp));
    
    fprintf(file, "[%s] [%s] %s\n", timestamp, logLevel, message);
    fclose(file);
}

// Function to print log entries from the log file
void printLogs() {
    FILE *file = fopen(LOG_FILE, "r");
    if (file == NULL) {
        perror("Could not open log file");
        return;
    }

    char buffer[MAX_LOG_SIZE + 40]; // Extra space for timestamp and level
    printf("Log Entries:\n");
    while (fgets(buffer, sizeof(buffer), file)) {
        printf("%s", buffer);
    }
    fclose(file);
}

// Function to filter log entries by level
void filterLogsByLevel(const char *level) {
    FILE *file = fopen(LOG_FILE, "r");
    if (file == NULL) {
        perror("Could not open log file");
        return;
    }

    char buffer[MAX_LOG_SIZE + 40];
    printf("Filtered Log Entries [%s]:\n", level);
    while (fgets(buffer, sizeof(buffer), file)) {
        if (strstr(buffer, level) != NULL) {
            printf("%s", buffer);
        }
    }
    fclose(file);
}

// Main function
int main() {
    char command[10];
    char logLevel[10];
    char message[MAX_LOG_SIZE];

    while (1) {
        printf("Choose an action:\n");
        printf("1. Write log\n");
        printf("2. View logs\n");
        printf("3. Filter logs by level\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        fgets(command, sizeof(command), stdin);

        if (strcmp(command, "1\n") == 0) {
            printf("Enter log level (INFO, WARNING, ERROR): ");
            fgets(logLevel, sizeof(logLevel), stdin);
            logLevel[strcspn(logLevel, "\n")] = 0; // Remove newline character
            
            printf("Enter log message: ");
            fgets(message, sizeof(message), stdin);
            message[strcspn(message, "\n")] = 0; // Remove newline character

            writeLog(logLevel, message);
            printf("Log entry added successfully.\n");
        } else if (strcmp(command, "2\n") == 0) {
            printLogs();
        } else if (strcmp(command, "3\n") == 0) {
            printf("Enter log level to filter (INFO, WARNING, ERROR): ");
            fgets(logLevel, sizeof(logLevel), stdin);
            logLevel[strcspn(logLevel, "\n")] = 0; // Remove newline character

            filterLogsByLevel(logLevel);
        } else if (strcmp(command, "4\n") == 0) {
            printf("Exiting...\n");
            break;
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}