//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_LINE 256
#define MAX_LOG_ENTRIES 100

// Enum for log severity levels
typedef enum {
    INFO,
    WARNING,
    ERROR
} LogLevel;

// Struct to represent a log entry
typedef struct {
    LogLevel level;
    char message[MAX_LOG_LINE];
} LogEntry;

// Function to parse a log line into a LogEntry
LogEntry parse_log_line(const char* line) {
    LogEntry entry;
    if (strstr(line, "INFO")) {
        entry.level = INFO;
        strcpy(entry.message, line + 5); // Skip "INFO: "
    } else if (strstr(line, "WARNING")) {
        entry.level = WARNING;
        strcpy(entry.message, line + 8); // Skip "WARNING: "
    } else if (strstr(line, "ERROR")) {
        entry.level = ERROR;
        strcpy(entry.message, line + 6); // Skip "ERROR: "
    } else {
        entry.level = -1; // Invalid entry
        strcpy(entry.message, "Unknown log level.");
    }
    return entry;
}

// Function to display the log entries
void display_logs(LogEntry entries[], int count) {
    printf("\n🎉 Happy Log Analysis Results 🎉\n");
    printf("------------------------------------\n");
    for (int i = 0; i < count; i++) {
        switch (entries[i].level) {
            case INFO:
                printf("🌟 INFO: %s", entries[i].message);
                break;
            case WARNING:
                printf("⚠️ WARNING: %s", entries[i].message);
                break;
            case ERROR:
                printf("🚫 ERROR: %s", entries[i].message);
                break;
            default:
                printf("❓ Unknown: %s", entries[i].message);
        }
    }
    printf("\n------------------------------------\n");
}

// Function to read log file and populate log entries
int read_log_file(const char* filename, LogEntry entries[]) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return -1;
    }

    char line[MAX_LOG_LINE];
    int count = 0;

    while (fgets(line, sizeof(line), file) && count < MAX_LOG_ENTRIES) {
        entries[count++] = parse_log_line(line);
    }

    fclose(file);
    return count;
}

// Main function
int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Usage: %s <logfile>\n", argv[0]);
        return 1;
    }

    LogEntry log_entries[MAX_LOG_ENTRIES];
    int log_count = read_log_file(argv[1], log_entries);

    if (log_count > 0) {
        display_logs(log_entries, log_count);
    } else {
        printf("No valid log entries found or error reading file.\n");
    }

    return 0;
}