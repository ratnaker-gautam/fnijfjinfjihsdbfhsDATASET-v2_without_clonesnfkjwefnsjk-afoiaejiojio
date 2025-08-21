//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_LOG_ENTRIES 1000

typedef struct {
    char timestamp[20];
    char logLevel[10];
    char message[MAX_LINE_LENGTH];
} LogEntry;

void parse_log_line(const char *line, LogEntry *entry) {
    sscanf(line, "%19s %9s %[^\n]", entry->timestamp, entry->logLevel, entry->message);
}

int is_error_log(const LogEntry *entry) {
    return strcmp(entry->logLevel, "ERROR") == 0;
}

int is_warning_log(const LogEntry *entry) {
    return strcmp(entry->logLevel, "WARNING") == 0;
}

void print_log_entry(const LogEntry *entry) {
    printf("[%s] [%s]: %s\n", entry->timestamp, entry->logLevel, entry->message);
}

void analyze_logs(const LogEntry *logs, int log_count) {
    int error_count = 0;
    int warning_count = 0;

    for (int i = 0; i < log_count; ++i) {
        if (is_error_log(&logs[i])) {
            error_count++;
            print_log_entry(&logs[i]);
        } else if (is_warning_log(&logs[i])) {
            warning_count++;
        }
    }

    printf("\nAnalysis Report:\n");
    printf("Total ERROR logs: %d\n", error_count);
    printf("Total WARNING logs: %d\n", warning_count);
}

void load_logs(const char *filename, LogEntry *logs, int *log_count) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open log file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    *log_count = 0;

    while (fgets(line, sizeof(line), file) && *log_count < MAX_LOG_ENTRIES) {
        parse_log_line(line, &logs[*log_count]);
        (*log_count)++;
    }

    fclose(file);
}

void print_all_logs(const LogEntry *logs, int log_count) {
    for (int i = 0; i < log_count; i++) {
        print_log_entry(&logs[i]);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <logfile>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *log_file = argv[1];
    LogEntry logs[MAX_LOG_ENTRIES];
    int log_count;

    load_logs(log_file, logs, &log_count);
    printf("Loaded %d log entries from %s\n", log_count, log_file);

    print_all_logs(logs, log_count);
    analyze_logs(logs, log_count);

    return EXIT_SUCCESS;
}