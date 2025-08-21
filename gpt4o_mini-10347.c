//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_LOG_ENTRIES 1000

typedef struct {
    char timestamp[20];
    char logLevel[10];
    char message[100];
} LogEntry;

LogEntry logEntries[MAX_LOG_ENTRIES];
int logCount = 0;

void addLogEntry(const char *line) {
    if (logCount >= MAX_LOG_ENTRIES) {
        fprintf(stderr, "Exceeded maximum log entries limit.\n");
        return;
    }
    
    sscanf(line, "%19s %9s %[^\n]", logEntries[logCount].timestamp, logEntries[logCount].logLevel, logEntries[logCount].message);
    logCount++;
}

void printLogEntries() {
    for (int i = 0; i < logCount; i++) {
        printf("%s [%s] %s\n", logEntries[i].timestamp, logEntries[i].logLevel, logEntries[i].message);
    }
}

void logLevelStatistics() {
    int infoCount = 0, warnCount = 0, errorCount = 0;
    
    for (int i = 0; i < logCount; i++) {
        if (strcmp(logEntries[i].logLevel, "INFO") == 0) {
            infoCount++;
        } else if (strcmp(logEntries[i].logLevel, "WARN") == 0) {
            warnCount++;
        } else if (strcmp(logEntries[i].logLevel, "ERROR") == 0) {
            errorCount++;
        }
    }
    
    double totalLogs = logCount;
    
    printf("\nLog Levels Statistics:\n");
    printf("INFO: %.2f%% (%d)\n", (infoCount / totalLogs) * 100, infoCount);
    printf("WARN: %.2f%% (%d)\n", (warnCount / totalLogs) * 100, warnCount);
    printf("ERROR: %.2f%% (%d)\n", (errorCount / totalLogs) * 100, errorCount);
}

void saveLogsToFile(const char* filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        fprintf(stderr, "Could not open file to save logs.\n");
        return;
    }
    
    for (int i = 0; i < logCount; i++) {
        fprintf(file, "%s %s %s\n", logEntries[i].timestamp, logEntries[i].logLevel, logEntries[i].message);
    }
    
    fclose(file);
    printf("Logs saved to %s\n", filename);
}

void displayHelp() {
    printf("Log Analysis Program\n");
    printf("Commands:\n");
    printf("1. read <filename> - Read log from a file.\n");
    printf("2. print - Print all log entries.\n");
    printf("3. stats - Display log level statistics.\n");
    printf("4. save <filename> - Save logs to a file.\n");
    printf("5. help - Display this help information.\n");
    printf("6. exit - Exit the program.\n");
}

void readLogFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open file for reading.\n");
        return;
    }
    
    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        addLogEntry(line);
    }

    fclose(file);
    printf("Logs read from %s\n", filename);
}

int main() {
    char command[MAX_LINE_LENGTH];

    printf("Welcome to the Log Analysis Tool!\n");
    displayHelp();

    while (1) {
        printf("\n> ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character
        
        if (strncmp(command, "read ", 5) == 0) {
            readLogFile(command + 5);
        } else if (strcmp(command, "print") == 0) {
            printLogEntries();
        } else if (strcmp(command, "stats") == 0) {
            logLevelStatistics();
        } else if (strncmp(command, "save ", 5) == 0) {
            saveLogsToFile(command + 5);
        } else if (strcmp(command, "help") == 0) {
            displayHelp();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting Log Analysis Tool.\n");
            break;
        } else {
            printf("Unknown command: %s\n", command);
        }
    }

    return 0;
}