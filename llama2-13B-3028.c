//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: standalone
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LOG_LENGTH 1024
#define MAX_ERRORS 10
#define MAX_WARNINGS 5

typedef enum {
    ERR,
    WARN,
    INFO
} log_level_t;

struct log_entry {
    log_level_t level;
    char message[MAX_LOG_LENGTH];
};

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    char *log_file = argv[1];
    FILE *log_fp = fopen(log_file, "r");
    if (!log_fp) {
        perror("Failed to open log file");
        return 2;
    }

    int errors = 0, warnings = 0, informationals = 0;
    struct log_entry current_entry;

    while (fscanf(log_fp, "%d %*d %*d %*d %*d %*d %*d %*d", &current_entry.level, current_entry.message) == 2) {
        switch (current_entry.level) {
            case ERR:
                errors++;
                break;
            case WARN:
                warnings++;
                break;
            case INFO:
                informationals++;
                break;
            default:
                break;
        }
    }

    fclose(log_fp);

    printf("Log Analysis Report\n");
    printf("--------------------\n");
    printf("Errors: %d (%d%% of total messages)\n", errors, (errors * 100) / (warnings + errors + informationals));
    printf("Warnings: %d (%d%% of total messages)\n", warnings, (warnings * 100) / (warnings + errors + informationals));
    printf("Informationals: %d (%d%% of total messages)\n", informationals, (informationals * 100) / (warnings + errors + informationals));

    return 0;
}