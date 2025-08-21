//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_MESSAGE_LENGTH 32
#define MAX_LOG_ENTRIES 1000

typedef struct {
    char level[MAX_MESSAGE_LENGTH];
    char message[MAX_LINE_LENGTH];
} LogEntry;

int log_count = 0;
LogEntry logs[MAX_LOG_ENTRIES];

void read_log_file(const char *filename);
void analyze_logs();
void filter_logs_by_keyword(const char *keyword);
void display_help();

int main(int argc, char *argv[]) {
    if (argc < 2) {
        display_help();
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];

    read_log_file(filename);
    analyze_logs();

    if (argc == 3) {
        const char *keyword = argv[2];
        filter_logs_by_keyword(keyword);
    }

    return EXIT_SUCCESS;
}

void read_log_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening log file");
        exit(EXIT_FAILURE);
    }

    while (fgets(logs[log_count].message, MAX_LINE_LENGTH, file)) {
        if (strstr(logs[log_count].message, "ERROR") != NULL) {
            strcpy(logs[log_count].level, "ERROR");
        } else if (strstr(logs[log_count].message, "WARNING") != NULL) {
            strcpy(logs[log_count].level, "WARNING");
        } else {
            strcpy(logs[log_count].level, "INFO");
        }
        log_count++;
        if (log_count >= MAX_LOG_ENTRIES) {
            break;
        }
    }
    fclose(file);
}

void analyze_logs() {
    int error_count = 0;
    int warning_count = 0;
    int info_count = 0;

    for (int i = 0; i < log_count; i++) {
        if (strcmp(logs[i].level, "ERROR") == 0) {
            error_count++;
        } else if (strcmp(logs[i].level, "WARNING") == 0) {
            warning_count++;
        } else {
            info_count++;
        }
    }

    printf("Log Analysis:\n");
    printf("Total Errors: %d\n", error_count);
    printf("Total Warnings: %d\n", warning_count);
    printf("Total Info Logs: %d\n", info_count);
}

void filter_logs_by_keyword(const char *keyword) {
    printf("\nFiltered Logs containing '%s':\n", keyword);
    for (int i = 0; i < log_count; i++) {
        if (strstr(logs[i].message, keyword) != NULL) {
            printf("Level: %s, Message: %s", logs[i].level, logs[i].message);
        }
    }
}

void display_help() {
    printf("Usage: log_analyzer <logfile> [<keyword>]\n");
    printf("Analyze log files to count different types of messages.\n");
    printf("<logfile> - Path to the log file to be analyzed.\n");
    printf("<keyword> - (Optional) Filter logs containing the specified keyword.\n");
    printf("Example:\n");
    printf("./log_analyzer app.log WARNING\n");
}