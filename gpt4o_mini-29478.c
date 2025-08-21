//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_SIZE 1024
#define MAX_LINE_SIZE 256

typedef struct {
    char timestamp[20];
    char level[10];
    char message[100];
} LogEntry;

int parse_line(char *line, LogEntry *entry) {
    // Assume log format: TIMESTAMP LEVEL MESSAGE
    char *token = strtok(line, " ");
    if (token == NULL) return 0; // No timestamp

    strncpy(entry->timestamp, token, sizeof(entry->timestamp));

    token = strtok(NULL, " ");
    if (token == NULL) return 0; // No level

    strncpy(entry->level, token, sizeof(entry->level));

    token = strtok(NULL, "");
    if (token == NULL) return 0; // No message

    strncpy(entry->message, token, sizeof(entry->message));
    return 1;
}

void analyze_logs(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open log file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_SIZE];
    LogEntry entries[MAX_LOG_SIZE];
    int count = 0;

    while (fgets(line, sizeof(line), file)) {
        if (parse_line(line, &entries[count])) {
            count++;
            if (count >= MAX_LOG_SIZE) {
                printf("Max log size reached, stopping reading.\n");
                break;
            }
        }
    }
    fclose(file);

    // Analyze the logs
    int error_count = 0, warning_count = 0, info_count = 0;
    for (int i = 0; i < count; i++) {
        if (strcmp(entries[i].level, "ERROR") == 0) {
            error_count++;
        } else if (strcmp(entries[i].level, "WARNING") == 0) {
            warning_count++;
        } else if (strcmp(entries[i].level, "INFO") == 0) {
            info_count++;
        }
    }

    // Output results
    printf("Log Analysis Summary:\n");
    printf("Total Entries: %d\n", count);
    printf("INFO Count: %d\n", info_count);
    printf("WARNING Count: %d\n", warning_count);
    printf("ERROR Count: %d\n", error_count);
}

void print_usage(const char *prog_name) {
    printf("Usage: %s <log_file>\n", prog_name);
    printf("Analyze the log file and present a summary of log levels.\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    analyze_logs(argv[1]);
    
    return EXIT_SUCCESS;
}