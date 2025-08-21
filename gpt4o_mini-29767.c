//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_LINE 256
#define MAX_LOG_ENTRIES 1000

typedef struct {
    time_t timestamp;
    char level[10];
    char message[MAX_LOG_LINE];
} LogEntry;

typedef struct {
    LogEntry entries[MAX_LOG_ENTRIES];
    int count;
} Log;

// Function prototypes
void initialize_log(Log *log);
void add_log_entry(Log *log, const char *level, const char *message);
void print_log(const Log *log);
void filter_log_by_level(const Log *log, const char *level);
void save_log_to_file(const Log *log, const char *filename);
void load_log_from_file(Log *log, const char *filename);

int main() {
    Log log;
    initialize_log(&log);

    // Adding sample log entries
    add_log_entry(&log, "INFO", "Application started.");
    add_log_entry(&log, "WARNING", "Low memory warning.");
    add_log_entry(&log, "ERROR", "Failed to connect to database.");
    add_log_entry(&log, "INFO", "User logged in.");
    add_log_entry(&log, "DEBUG", "Debugging connection pool.");
    add_log_entry(&log, "ERROR", "Unable to open configuration file.");

    // Print all log entries
    printf("All Log Entries:\n");
    print_log(&log);

    // Filter by ERROR level
    printf("\nFiltered Log Entries (ERROR):\n");
    filter_log_by_level(&log, "ERROR");

    // Save log to file
    save_log_to_file(&log, "log.txt");

    // Load log from file
    Log loaded_log;
    initialize_log(&loaded_log);
    load_log_from_file(&loaded_log, "log.txt");

    // Print loaded log entries
    printf("\nLoaded Log Entries from file:\n");
    print_log(&loaded_log);

    return 0;
}

void initialize_log(Log *log) {
    log->count = 0;
}

void add_log_entry(Log *log, const char *level, const char *message) {
    if (log->count < MAX_LOG_ENTRIES) {
        log->entries[log->count].timestamp = time(NULL);
        strncpy(log->entries[log->count].level, level, sizeof(log->entries[log->count].level) - 1);
        strncpy(log->entries[log->count].message, message, sizeof(log->entries[log->count].message) - 1);
        log->count++;
    } else {
        printf("Log is full. Cannot add new entry.\n");
    }
}

void print_log(const Log *log) {
    for (int i = 0; i < log->count; i++) {
        char time_str[20];
        strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", localtime(&log->entries[i].timestamp));
        printf("[%s] [%s] %s\n", time_str, log->entries[i].level, log->entries[i].message);
    }
}

void filter_log_by_level(const Log *log, const char *level) {
    for (int i = 0; i < log->count; i++) {
        if (strcmp(log->entries[i].level, level) == 0) {
            char time_str[20];
            strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", localtime(&log->entries[i].timestamp));
            printf("[%s] [%s] %s\n", time_str, log->entries[i].level, log->entries[i].message);
        }
    }
}

void save_log_to_file(const Log *log, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file) {
        for (int i = 0; i < log->count; i++) {
            fprintf(file, "%ld,%s,%s\n", log->entries[i].timestamp, log->entries[i].level, log->entries[i].message);
        }
        fclose(file);
    } else {
        printf("Failed to open file for writing: %s\n", filename);
    }
}

void load_log_from_file(Log *log, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file) {
        while (fscanf(file, "%ld,%[^,],%[^\n]\n", &log->entries[log->count].timestamp, log->entries[log->count].level, log->entries[log->count].message) == 3) {
            log->count++;
            if (log->count >= MAX_LOG_ENTRIES) {
                break;
            }
        }
        fclose(file);
    } else {
        printf("Failed to open file for reading: %s\n", filename);
    }
}