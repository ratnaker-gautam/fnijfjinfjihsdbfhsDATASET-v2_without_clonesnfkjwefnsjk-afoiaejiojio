//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: configurable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <time.h>
#include <assert.h>

#define MAX_LINE_LENGTH 1024
#define MAX_LOG_SIZE 1048576

typedef struct {
    char *filename;
    char *report_format;
    int threshold;
} config_t;

config_t config = {
    .filename = "example.log",
    .report_format = "%d %p %c %m",
    .threshold = 3,
};

int main(int argc, char *argv[]) {
    if (argc > 1) {
        config.filename = argv[1];
    }

    if (access(config.filename, F_OK) == -1) {
        perror("Failed to access log file");
        return 1;
    }

    struct stat stat_buf;
    stat(config.filename, &stat_buf);
    long log_size = stat_buf.st_size;
    long line_count = 0;

    if (log_size > MAX_LOG_SIZE) {
        fprintf(stderr, "Log file is too large (%ld bytes)\n", log_size);
        return 2;
    }

    FILE *log_file = fopen(config.filename, "r");
    if (!log_file) {
        perror("Failed to open log file");
        return 3;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, log_file)) {
        line_count++;

        // Check for warning and error messages
        if (strncmp(line, "WARNING:", 8) == 0 ||
            strncmp(line, "ERROR:", 6) == 0) {
            if (config.threshold == 0 || line_count >= config.threshold) {
                fprintf(stderr, "%s\n", line);
            }
        }
    }

    fclose(log_file);

    // Generate report
    if (config.report_format) {
        char report[1024];
        snprintf(report, sizeof(report), config.report_format, line_count, log_size);
        printf("%s\n", report);
    }

    return 0;
}