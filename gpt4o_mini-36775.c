//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_LOG_ENTRIES 1000

typedef struct {
    char timestamp[20];
    char level[10];
    char message[100];
} LogEntry;

LogEntry log_entries[MAX_LOG_ENTRIES];
int log_count = 0;

void parse_line(const char *line);
void display_logs(int count);
int load_logs(const char *filename);
void filter_logs(const char *level);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <log_file>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    const char *logfile = argv[1];
    
    if (load_logs(logfile) == -1) {
        return EXIT_FAILURE;
    }

    printf("\nLoaded %d log entries.\n", log_count);
    display_logs(log_count);
    
    printf("\nFilter logs by level (INFO, WARNING, ERROR): ");
    char level[10];
    scanf("%s", level);
    
    filter_logs(level);
    
    return EXIT_SUCCESS;
}

int load_logs(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open log file");
        return -1;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file) != NULL) {
        parse_line(line);
    }
    
    fclose(file);
    return 0;
}

void parse_line(const char *line) {
    if (log_count >= MAX_LOG_ENTRIES) {
        fprintf(stderr, "Maximum log entries reached. Skipping further entries.\n");
        return;
    }
    
    // Assuming log format: [timestamp] [log_level] - message
    char *token;
    char *line_copy = strdup(line);
    
    token = strtok(line_copy, " ");
    if (token) strncpy(log_entries[log_count].timestamp, token + 1, 19);

    token = strtok(NULL, " ");
    if (token) strncpy(log_entries[log_count].level, token, 9);

    token = strtok(NULL, "\n");
    if (token) strncpy(log_entries[log_count].message, token + 3, 99);

    log_count++;
    free(line_copy);
}

void display_logs(int count) {
    printf("\n--- Log Entries ---\n");
    for (int i = 0; i < count; i++) {
        printf("[%s] [%s] - %s\n", log_entries[i].timestamp, log_entries[i].level, log_entries[i].message);
    }
}

void filter_logs(const char *level) {
    printf("\n--- Filtered Logs [%s] ---\n", level);
    for (int i = 0; i < log_count; i++) {
        if (strcasecmp(log_entries[i].level, level) == 0) {
            printf("[%s] [%s] - %s\n", log_entries[i].timestamp, log_entries[i].level, log_entries[i].message);
        }
    }
}