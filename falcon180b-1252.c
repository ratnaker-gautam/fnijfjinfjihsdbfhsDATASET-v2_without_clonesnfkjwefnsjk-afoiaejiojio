//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_LINE_LENGTH 1024
#define MAX_NUM_LOG_LINES 100000

typedef struct {
    char line[MAX_LOG_LINE_LENGTH];
    int line_number;
} log_line;

int num_log_lines;
log_line log[MAX_NUM_LOG_LINES];

void read_log_file(FILE *fp) {
    char line[MAX_LOG_LINE_LENGTH];
    log_line *log_ptr = log;
    int line_number = 0;

    while (fgets(line, MAX_LOG_LINE_LENGTH, fp)!= NULL) {
        if (line_number >= MAX_NUM_LOG_LINES) {
            printf("Error: Reached maximum number of log lines.\n");
            exit(1);
        }

        strcpy(log_ptr->line, line);
        log_ptr->line_number = line_number++;
        log_ptr++;
    }

    num_log_lines = line_number;
}

void print_log_lines() {
    printf("Log file analysis:\n");
    printf("--------------------\n");

    if (num_log_lines == 0) {
        printf("Empty log file.\n");
        return;
    }

    int total_bytes = 0;
    int total_errors = 0;
    int total_warnings = 0;

    for (int i = 0; i < num_log_lines; i++) {
        if (log[i].line_number == 0) {
            printf("\n");
        }

        printf("%d: %s\n", log[i].line_number, log[i].line);

        if (strstr(log[i].line, "error")) {
            total_errors++;
        } else if (strstr(log[i].line, "warning")) {
            total_warnings++;
        }

        total_bytes += strlen(log[i].line) + 1;
    }

    printf("\n");
    printf("Total bytes: %d\n", total_bytes);
    printf("Total errors: %d\n", total_errors);
    printf("Total warnings: %d\n", total_warnings);
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open log file.\n");
        exit(1);
    }

    read_log_file(fp);
    fclose(fp);

    print_log_lines();

    return 0;
}