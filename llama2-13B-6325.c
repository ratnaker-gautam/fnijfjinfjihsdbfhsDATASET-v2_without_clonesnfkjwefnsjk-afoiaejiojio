//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>

#define MAX_LOG_LENGTH 1024
#define MAX_ERRORS 100
#define MAX_WARNINGS 50

typedef enum {
    LOG_ERROR,
    LOG_WARNING,
    LOG_INFO
} log_level_t;

struct log_entry {
    log_level_t level;
    char timestamp[20];
    char message[MAX_LOG_LENGTH];
};

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    FILE *log_file = fopen(argv[1], "r");
    if (!log_file) {
        perror("Failed to open log file");
        return 2;
    }

    char buffer[MAX_LOG_LENGTH];
    struct log_entry current_entry;

    int errors = 0;
    int warnings = 0;

    while (fgets(buffer, MAX_LOG_LENGTH, log_file)) {
        if (sscanf(buffer, "%*d %*d %*d %*d %*d %*d %*d %*d %*d %*d %*d",
                   current_entry.timestamp, current_entry.message) != 2) {
            continue;
        }

        if (strstr(current_entry.message, "error")) {
            errors++;
        } else if (strstr(current_entry.message, "warning")) {
            warnings++;
        } else {
            printf("%s: %s\n", current_entry.timestamp, current_entry.message);
        }
    }

    fclose(log_file);

    printf("Log Analysis Report\n");
    printf("--------------------\n");
    printf("Errors: %d\n", errors);
    printf("Warnings: %d\n", warnings);

    return 0;
}