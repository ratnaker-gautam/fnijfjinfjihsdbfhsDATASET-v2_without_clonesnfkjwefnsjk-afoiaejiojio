//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_SIZE 1024
#define MAX_ENTRIES 100

typedef struct {
    char timestamp[20];
    char logLevel[10];
    char message[MAX_LOG_SIZE];
} LogEntry;

typedef struct {
    LogEntry entries[MAX_ENTRIES];
    int count;
} LogAnalyzer;

void initializeLogAnalyzer(LogAnalyzer *la) {
    la->count = 0;
}

void logMessage(LogAnalyzer *la, const char *level, const char *message) {
    if (la->count < MAX_ENTRIES) {
        time_t now;
        time(&now);
        struct tm *local = localtime(&now);

        strftime(la->entries[la->count].timestamp, sizeof(la->entries[la->count].timestamp), "%Y-%m-%d %H:%M:%S", local);
        strncpy(la->entries[la->count].logLevel, level, sizeof(la->entries[la->count].logLevel));
        strncpy(la->entries[la->count].message, message, sizeof(la->entries[la->count].message));
        
        la->count++;
    } else {
        printf("Log capacity reached. Unable to add more entries.\n");
    }
}

void printLogs(LogAnalyzer *la) {
    printf("Log Entries:\n");
    printf("-----------------------------------------------------\n");
    for (int i = 0; i < la->count; i++) {
        printf("%s [%s]: %s\n", la->entries[i].timestamp, la->entries[i].logLevel, la->entries[i].message);
    }
    printf("-----------------------------------------------------\n");
}

void filterLogsByLevel(LogAnalyzer *la, const char *level) {
    printf("Filtered Logs for Level: %s\n", level);
    printf("-----------------------------------------------------\n");
    for (int i = 0; i < la->count; i++) {
        if (strcmp(la->entries[i].logLevel, level) == 0) {
            printf("%s [%s]: %s\n", la->entries[i].timestamp, la->entries[i].logLevel, la->entries[i].message);
        }
    }
    printf("-----------------------------------------------------\n");
}

void saveLogsToFile(LogAnalyzer *la, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error opening file for logging.\n");
        return;
    }
    for (int i = 0; i < la->count; i++) {
        fprintf(file, "%s [%s]: %s\n", la->entries[i].timestamp, la->entries[i].logLevel, la->entries[i].message);
    }
    fclose(file);
    printf("Logs saved to %s\n", filename);
}

int main() {
    LogAnalyzer la;
    initializeLogAnalyzer(&la);

    logMessage(&la, "INFO", "System startup initiated.");
    logMessage(&la, "DEBUG", "Loading configuration files.");
    logMessage(&la, "ERROR", "Failed to load configuration file.");
    logMessage(&la, "INFO", "Configuration loaded successfully.");
    logMessage(&la, "WARNING", "Low disk space warning.");
    logMessage(&la, "DEBUG", "User x logged in.");
    logMessage(&la, "INFO", "Process completed successfully.");
    
    printLogs(&la);
    
    filterLogsByLevel(&la, "DEBUG");

    saveLogsToFile(&la, "log_entries.txt");

    return 0;
}