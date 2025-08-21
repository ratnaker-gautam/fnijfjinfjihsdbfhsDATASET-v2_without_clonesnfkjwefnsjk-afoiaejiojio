//MISTRAL-7B DATASET v1.0 Category: Log analysis ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

typedef struct {
    time_t timestamp;
    char level[10];
    int thread_id;
    int process_id;
    char message[256];
} LogEntry;

void parse_log_line(char *line, LogEntry *entry) {
    char *token;
    sscanf(line, "%ld %[^:]: %d %d %[^]]", &entry->timestamp, entry->level, &entry->thread_id, &entry->process_id);
    token = strtok(line, ": ");
    int i = 0;
    while (token != NULL) {
        if (i < 255) {
            entry->message[i++] = token[0];
        }
        token = strtok(NULL, ": ");
    }
    entry->message[i] = '\0';
}

int main(int argc, char *argv[]) {
    FILE *log_file;
    char line[256];
    LogEntry entry;
    int total_errors = 0;

    if (argc != 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    log_file = fopen(argv[1], "r");
    if (log_file == NULL) {
        perror("Error opening log file");
        return 1;
    }

    while (fgets(line, sizeof(line), log_file) != NULL) {
        parse_log_line(line, &entry);
        if (strcmp(entry.level, "error") == 0) {
            total_errors++;
            printf("Error: %s at %ld (thread %d, process %d)\n", entry.message, entry.timestamp, entry.thread_id, entry.process_id);
        }
    }

    fclose(log_file);
    printf("Total errors: %d\n", total_errors);

    return 0;
}