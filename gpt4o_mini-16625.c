//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LINE_LENGTH 256
#define MAX_LOG_ENTRIES 1000

typedef struct {
    time_t timestamp;
    char log_level[10];
    char message[200];
} LogEntry;

// Function to parse a single log line into a LogEntry structure
int parse_log_line(const char *line, LogEntry *entry) {
    char time_buffer[30];
    int scanned = sscanf(line, "%29s %9s %[^\n]", time_buffer, entry->log_level, entry->message);
    if (scanned < 3) {
        return 0;
    }

    struct tm tm;
    strptime(time_buffer, "%Y-%m-%d %H:%M:%S", &tm);
    entry->timestamp = mktime(&tm);
    return 1;
}

// Function to load log entries from a file
int load_logs(const char *filename, LogEntry logs[], int max_entries) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open log file");
        return -1;
    }

    int count = 0;
    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file) && count < max_entries) {
        if (parse_log_line(line, &logs[count])) {
            count++;
        }
    }

    fclose(file);
    return count;
}

// Function to filter log entries by log level
void filter_logs_by_level(LogEntry logs[], int count, const char *level) {
    printf("Filtered logs for level: %s\n", level);
    for (int i = 0; i < count; i++) {
        if (strcmp(logs[i].log_level, level) == 0) {
            printf("%s: %s\n", ctime(&logs[i].timestamp), logs[i].message);
        }
    }
}

// Function to count log entries by level
void count_logs_by_level(LogEntry logs[], int count) {
    int critical_count = 0, error_count = 0, warning_count = 0, info_count = 0;

    for (int i = 0; i < count; i++) {
        if (strcmp(logs[i].log_level, "CRITICAL") == 0)
            critical_count++;
        else if (strcmp(logs[i].log_level, "ERROR") == 0)
            error_count++;
        else if (strcmp(logs[i].log_level, "WARNING") == 0)
            warning_count++;
        else if (strcmp(logs[i].log_level, "INFO") == 0)
            info_count++;
    }

    printf("Log Level Counts:\n");
    printf("CRITICAL: %d\n", critical_count);
    printf("ERROR: %d\n", error_count);
    printf("WARNING: %d\n", warning_count);
    printf("INFO: %d\n", info_count);
}

// Function to print all log entries
void print_all_logs(LogEntry logs[], int count) {
    printf("\nAll logged entries:\n");
    for (int i = 0; i < count; i++) {
        printf("%s: [%s] %s\n", ctime(&logs[i].timestamp), logs[i].log_level, logs[i].message);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    const char *log_file = argv[1];
    LogEntry logs[MAX_LOG_ENTRIES];
    
    int log_count = load_logs(log_file, logs, MAX_LOG_ENTRIES);
    if (log_count < 0) {
        return 1;
    }

    print_all_logs(logs, log_count);
    count_logs_by_level(logs, log_count);
    filter_logs_by_level(logs, log_count, "ERROR");

    return 0;
}