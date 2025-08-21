//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_LOG_LEVEL 10

typedef struct {
    char log_level[MAX_LOG_LEVEL];
    int count;
} LogEntry;

void process_log_file(const char *filename, LogEntry *log_summary, int *size) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open log file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        char *level = strtok(line, " ");
        if (level) {
            int found = 0;
            for (int i = 0; i < *size; i++) {
                if (strcmp(log_summary[i].log_level, level) == 0) {
                    log_summary[i].count++;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                strncpy(log_summary[*size].log_level, level, MAX_LOG_LEVEL);
                log_summary[*size].count = 1;
                (*size)++;
            }
        }
    }
    fclose(file);
}

void print_log_summary(LogEntry *log_summary, int size) {
    printf("Log Summary:\n");
    for (int i = 0; i < size; i++) {
        printf("%s: %d\n", log_summary[i].log_level, log_summary[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <logfile>\n", argv[0]);
        return EXIT_FAILURE;
    }

    LogEntry log_summary[MAX_LINE_LENGTH]; // Storage for log summaries
    int log_count = 0; // Number of unique log levels

    // Processing the log file
    process_log_file(argv[1], log_summary, &log_count);
    
    // Print the summary
    print_log_summary(log_summary, log_count);

    return EXIT_SUCCESS;
}