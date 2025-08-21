//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LINE_LIMIT 100
#define ERROR_THRESHOLD 5
#define WARNING_THRESHOLD 10

typedef struct {
    char timestamp[20];
    char level[10];
    char message[100];
} LogEntry;

typedef struct {
    LogEntry entries[LINE_LIMIT];
    int count;
} LogFile;

void generate_log_entry(LogFile *log, const char *level, const char *message) {
    if (log->count < LINE_LIMIT) {
        time_t now = time(NULL);
        struct tm *t = localtime(&now);
        strftime(log->entries[log->count].timestamp, sizeof(log->entries[log->count].timestamp), "%Y-%m-%d %H:%M:%S", t);
        strcpy(log->entries[log->count].level, level);
        strcpy(log->entries[log->count].message, message);
        log->count++;
    } else {
        printf("Log limit reached! Cannot add more entries.\n");
    }
}

void print_log(const LogFile *log) {
    for (int i = 0; i < log->count; i++) {
        printf("[%s] [%s]: %s\n", log->entries[i].timestamp, log->entries[i].level, log->entries[i].message);
    }
}

int count_logs_by_level(const LogFile *log, const char *level) {
    int count = 0;
    for (int i = 0; i < log->count; i++) {
        if (strcmp(log->entries[i].level, level) == 0) {
            count++;
        }
    }
    return count;
}

void analyze_logs(const LogFile *log) {
    int error_count = count_logs_by_level(log, "ERROR");
    int warning_count = count_logs_by_level(log, "WARNING");

    printf("\n--- Log Analysis Report ---\n");
    printf("Total Entries: %d\n", log->count);
    printf("ERROR Count: %d\n", error_count);
    printf("WARNING Count: %d\n", warning_count);

    if (error_count > ERROR_THRESHOLD) {
        printf("Critical: Too many ERROR entries!\n");
    }
    if (warning_count > WARNING_THRESHOLD) {
        printf("Caution: High WARNING entries!\n");
    }
}

void generate_sample_logs(LogFile *log) {
    generate_log_entry(log, "INFO", "System initialized.");
    generate_log_entry(log, "WARNING", "Disk usage is above 80%.");
    generate_log_entry(log, "ERROR", "Failed to open configuration file.");
    generate_log_entry(log, "INFO", "User logged in.");
    generate_log_entry(log, "WARNING", "High memory usage detected.");
    generate_log_entry(log, "ERROR", "Network timeout.");
    generate_log_entry(log, "INFO", "Data processing started.");
    generate_log_entry(log, "WARNING", "Low disk space.");
    generate_log_entry(log, "ERROR", "Database connection failed.");
    generate_log_entry(log, "INFO", "Data processing completed.");
    // Add more logs to simulate growing log data...
    for (int i = 0; i < 15; i++) {
        generate_log_entry(log, "INFO", "Routine info log entry.");
    }
}

int main() {
    LogFile log = { .count = 0 };

    generate_sample_logs(&log);
    print_log(&log);
    analyze_logs(&log);

    return 0;
}