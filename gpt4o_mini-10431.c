//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_SIZE 1024
#define LOG_ENTRY_SIZE 256
#define SHOCK_THRESHOLD 5

typedef struct {
    char entries[MAX_LOG_SIZE][LOG_ENTRY_SIZE];
    int count;
} Log;

void initializeLog(Log *log) {
    log->count = 0;
}

void addLogEntry(Log *log, const char *entry) {
    if (log->count < MAX_LOG_SIZE) {
        strncpy(log->entries[log->count], entry, LOG_ENTRY_SIZE);
        log->entries[log->count][LOG_ENTRY_SIZE - 1] = '\0'; // Ensure null-termination
        log->count++;
    } else {
        printf("Log is full! Cannot add new entries!\n");
    }
}

void printLog(Log *log) {
    printf("=== Log Entries ===\n");
    for (int i = 0; i < log->count; i++) {
        printf("[%d] %s\n", i + 1, log->entries[i]);
    }
}

void analyzeLog(Log *log) {
    int shockCount = 0;
    printf("Analyzing log for shocking events...\n");
    
    for (int i = 0; i < log->count; i++) {
        if (strstr(log->entries[i], "ERROR") != NULL || strstr(log->entries[i], "CRITICAL") != NULL) {
            shockCount++;
            printf("SHOCKING ENTRY: %s\n", log->entries[i]);
        }
    }
    
    // Provide a shocking summary
    if (shockCount >= SHOCK_THRESHOLD) {
        printf("WARNING: There are %d shocking events in the log! Prepare yourself!\n", shockCount);
    } else {
        printf("Analysis complete: Only %d shocking events found. You're relatively safe!\n", shockCount);
    }
}

void saveLogToFile(Log *log, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("ERROR: Could not open file for writing: %s\n", filename);
        return;
    }
    
    for (int i = 0; i < log->count; i++) {
        fprintf(file, "%s\n", log->entries[i]);
    }
    
    fclose(file);
    printf("Log successfully saved to %s\n", filename);
}

int main() {
    Log myLog;
    initializeLog(&myLog);

    // Simulating the log generation
    addLogEntry(&myLog, "INFO: Program started successfully.");
    addLogEntry(&myLog, "WARNING: Low memory detected.");
    addLogEntry(&myLog, "ERROR: Unable to open file.");
    addLogEntry(&myLog, "INFO: Processing data.");
    addLogEntry(&myLog, "CRITICAL: Database connection lost!");
    addLogEntry(&myLog, "INFO: Data processed successfully.");
    addLogEntry(&myLog, "ERROR: Server unreachable.");
    addLogEntry(&myLog, "WARNING: High CPU usage noted.");

    // Print log entries
    printLog(&myLog);
    
    // Analyze the log for shocking events
    analyzeLog(&myLog);
    
    // Save log to a file
    saveLogToFile(&myLog, "log_analysis.txt");
    
    return 0;
}