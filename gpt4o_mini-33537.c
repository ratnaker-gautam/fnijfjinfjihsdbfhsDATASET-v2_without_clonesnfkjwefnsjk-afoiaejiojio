//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_LINES 1000
#define LOG_LINE_LENGTH 256

typedef struct {
    char timestamp[30];
    char logLevel[10];
    char message[LOG_LINE_LENGTH];
} LogEntry;

typedef struct {
    LogEntry entries[MAX_LOG_LINES];
    int count;
} LogDatabase;

// Function Prototypes
void initializeLogDatabase(LogDatabase *db);
void addLogEntry(LogDatabase *db, const char *level, const char *message);
void displayLogs(const LogDatabase *db);
void filterLogsByLevel(const LogDatabase *db, const char *level);
void saveLogsToFile(const LogDatabase *db, const char *filename);
void loadLogsFromFile(LogDatabase *db, const char *filename);
void auditLogs(LogDatabase *db);

int main() {
    LogDatabase db;
    initializeLogDatabase(&db);

    // Sample data
    addLogEntry(&db, "INFO", "System initialized successfully.");
    addLogEntry(&db, "WARN", "Memory usage is at 85%.");
    addLogEntry(&db, "ERROR", "Could not connect to the server.");
    addLogEntry(&db, "INFO", "User logged in: user_1");

    // Display the logs
    printf("Displaying all logs:\n");
    displayLogs(&db);

    // Filter logs by level
    printf("\nFiltering logs by level 'ERROR':\n");
    filterLogsByLevel(&db, "ERROR");

    // Save and load logs
    saveLogsToFile(&db, "logs.txt");
    LogDatabase loadedDb;
    initializeLogDatabase(&loadedDb);
    loadLogsFromFile(&loadedDb, "logs.txt");
    
    // Display loaded logs
    printf("\nDisplaying loaded logs:\n");
    displayLogs(&loadedDb);

    // Audit logs
    auditLogs(&loadedDb);

    return 0;
}

void initializeLogDatabase(LogDatabase *db) {
    db->count = 0;
}

void addLogEntry(LogDatabase *db, const char *level, const char *message) {
    if (db->count >= MAX_LOG_LINES) {
        printf("Log database is full. Cannot add new entries.\n");
        return;
    }

    time_t now = time(NULL);
    strftime(db->entries[db->count].timestamp, sizeof(db->entries[db->count].timestamp), "%Y-%m-%d %H:%M:%S", localtime(&now));
    strncpy(db->entries[db->count].logLevel, level, sizeof(db->entries[db->count].logLevel) - 1);
    strncpy(db->entries[db->count].message, message, sizeof(db->entries[db->count].message) - 1);
    db->count++;
}

void displayLogs(const LogDatabase *db) {
    for (int i = 0; i < db->count; i++) {
        printf("[%s] [%s] %s\n", db->entries[i].timestamp, db->entries[i].logLevel, db->entries[i].message);
    }
}

void filterLogsByLevel(const LogDatabase *db, const char *level) {
    for (int i = 0; i < db->count; i++) {
        if (strcmp(db->entries[i].logLevel, level) == 0) {
            printf("[%s] [%s] %s\n", db->entries[i].timestamp, db->entries[i].logLevel, db->entries[i].message);
        }
    }
}

void saveLogsToFile(const LogDatabase *db, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error opening file for writing: %s\n", filename);
        return;
    }

    for (int i = 0; i < db->count; i++) {
        fprintf(file, "[%s] [%s] %s\n", db->entries[i].timestamp, db->entries[i].logLevel, db->entries[i].message);
    }

    fclose(file);
    printf("Logs saved to %s\n", filename);
}

void loadLogsFromFile(LogDatabase *db, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file for reading: %s\n", filename);
        return;
    }

    char line[LOG_LINE_LENGTH + 40];
    while (fgets(line, sizeof(line), file)) {
        char timestamp[30], level[10], message[LOG_LINE_LENGTH];
        sscanf(line, "[%29[^]]] [%9[^]] %255[^\n]", timestamp, level, message);
        addLogEntry(db, level, message);
    }

    fclose(file);
    printf("Logs loaded from %s\n", filename);
}

void auditLogs(LogDatabase *db) {
    printf("\nBeginning audit of logs...\n");
    int infoCount = 0, warnCount = 0, errorCount = 0;

    for (int i = 0; i < db->count; i++) {
        if (strcmp(db->entries[i].logLevel, "INFO") == 0) {
            infoCount++;
        } else if (strcmp(db->entries[i].logLevel, "WARN") == 0) {
            warnCount++;
        } else if (strcmp(db->entries[i].logLevel, "ERROR") == 0) {
            errorCount++;
        }
    }

    printf("Audit Summary:\n");
    printf("INFO Logs: %d\n", infoCount);
    printf("WARN Logs: %d\n", warnCount);
    printf("ERROR Logs: %d\n", errorCount);
}