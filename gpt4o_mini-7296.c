//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LOG_FILE "cyber_log.txt"
#define MAX_LOG_ENTRIES 100
#define MAX_MESSAGE_LENGTH 256

typedef struct {
    time_t timestamp;
    char message[MAX_MESSAGE_LENGTH];
    char severity[10];
} LogEntry;

typedef struct {
    LogEntry entries[MAX_LOG_ENTRIES];
    int count;
} Log;

void initialize_log(Log *log) {
    log->count = 0;
}

void add_log_entry(Log *log, const char *message, const char *severity) {
    if (log->count >= MAX_LOG_ENTRIES) {
        printf("Log capacity reached. Unable to log new entries.\n");
        return;
    }
    log->entries[log->count].timestamp = time(NULL);
    strncpy(log->entries[log->count].message, message, MAX_MESSAGE_LENGTH);
    strncpy(log->entries[log->count].severity, severity, sizeof(log->entries[log->count].severity));
    log->count++;
}

void display_logs(const Log *log) {
    printf("\n*** Cyber Log Entries ***\n");
    for (int i = 0; i < log->count; i++) {
        char timestr[26];
        ctime_r(&log->entries[i].timestamp, timestr);
        timestr[strlen(timestr) - 1] = 0; // Remove newline
        printf("[%s] [%s] %s\n", timestr, log->entries[i].severity, log->entries[i].message);
    }
}

void save_logs_to_file(const Log *log) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        perror("Failed to open log file");
        return;
    }
    
    for (int i = 0; i < log->count; i++) {
        char timestr[26];
        ctime_r(&log->entries[i].timestamp, timestr);
        timestr[strlen(timestr) - 1] = 0; // Remove newline
        fprintf(file, "[%s] [%s] %s\n", timestr, log->entries[i].severity, log->entries[i].message);
    }
    
    fclose(file);
}

void filter_logs(const Log *log, const char *severity) {
    printf("\n*** Filtered Logs: Severity %s ***\n", severity);
    for (int i = 0; i < log->count; i++) {
        if (strcmp(log->entries[i].severity, severity) == 0) {
            char timestr[26];
            ctime_r(&log->entries[i].timestamp, timestr);
            timestr[strlen(timestr) - 1] = 0; // Remove newline
            printf("[%s] %s\n", timestr, log->entries[i].message);
        }
    }
}

void simulate_cyber_log(Log *log) {
    add_log_entry(log, "Neural Interface Booted", "INFO");
    add_log_entry(log, "Data Spike Detected on Node 7", "WARNING");
    add_log_entry(log, "Memory Access Violation!", "ERROR");
    add_log_entry(log, "User Jacked-In Successfully", "INFO");
    add_log_entry(log, "Unauthorized Access Attempt", "ALERT");
}

int main() {
    Log myLog;
    initialize_log(&myLog);
    
    simulate_cyber_log(&myLog);
    
    display_logs(&myLog);
    
    save_logs_to_file(&myLog);
    
    filter_logs(&myLog, "ERROR");
    filter_logs(&myLog, "WARNING");
    
    return 0;
}