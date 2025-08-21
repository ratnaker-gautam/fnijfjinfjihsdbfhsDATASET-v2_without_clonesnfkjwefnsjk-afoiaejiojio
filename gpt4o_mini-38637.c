//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_LOG_LINES 1000

typedef struct {
    char timestamp[20];
    char log_level[10];
    char message[MAX_LINE_LENGTH];
} LogEntry;

LogEntry log_entries[MAX_LOG_LINES];
int log_count = 0;

void parse_log_line(char *line) {
    char *timestamp = strtok(line, " ");
    char *log_level = strtok(NULL, " ");
    char *message = strtok(NULL, "\n");

    if (timestamp && log_level && message) {
        strcpy(log_entries[log_count].timestamp, timestamp);
        strcpy(log_entries[log_count].log_level, log_level);
        strcpy(log_entries[log_count].message, message);
        log_count++;
    }
}

void load_logs(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening log file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file) && log_count < MAX_LOG_LINES) {
        parse_log_line(line);
    }

    fclose(file);
}

void filter_logs_by_level(const char *level) {
    printf("Filtered logs for level: %s\n", level);
    for (int i = 0; i < log_count; i++) {
        if (strcmp(log_entries[i].log_level, level) == 0) {
            printf("[%s] [%s]: %s\n", log_entries[i].timestamp, log_entries[i].log_level, log_entries[i].message);
        }
    }
}

void display_all_logs() {
    printf("Displaying all logs:\n");
    for (int i = 0; i < log_count; i++) {
        printf("[%s] [%s]: %s\n", log_entries[i].timestamp, log_entries[i].log_level, log_entries[i].message);
    }
}

void count_log_levels() {
    int info_count = 0, warn_count = 0, error_count = 0;

    for (int i = 0; i < log_count; i++) {
        if (strcmp(log_entries[i].log_level, "INFO") == 0) info_count++;
        else if (strcmp(log_entries[i].log_level, "WARNING") == 0) warn_count++;
        else if (strcmp(log_entries[i].log_level, "ERROR") == 0) error_count++;
    }

    printf("Log Level Counts:\n");
    printf("INFO: %d\n", info_count);
    printf("WARNING: %d\n", warn_count);
    printf("ERROR: %d\n", error_count);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <log_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    load_logs(argv[1]);

    char command[50];
    while (1) {
        printf("\nAvailable commands: show, filter [LEVEL], count, exit\n");
        printf("Enter command: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = '\0'; // Remove newline

        if (strcmp(command, "show") == 0) {
            display_all_logs();
        } else if (strncmp(command, "filter ", 7) == 0) {
            filter_logs_by_level(command + 7);
        } else if (strcmp(command, "count") == 0) {
            count_log_levels();
        } else if (strcmp(command, "exit") == 0) {
            break;
        } else {
            printf("Unknown command: %s\n", command);
        }
    }

    return EXIT_SUCCESS;
}