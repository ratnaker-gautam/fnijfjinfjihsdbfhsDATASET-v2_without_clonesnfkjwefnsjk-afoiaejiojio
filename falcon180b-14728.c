//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_LINE_LENGTH 1024
#define MAX_NUM_LOG_LINES 1000

typedef struct {
    char *log_line;
    int line_number;
    int num_words;
} LogLine;

int main(int argc, char *argv[]) {
    FILE *log_file;
    char log_line[MAX_LOG_LINE_LENGTH];
    char *token;
    int num_log_lines = 0;
    LogLine log_lines[MAX_NUM_LOG_LINES];

    if (argc!= 2) {
        printf("Usage: %s <log_file_path>\n", argv[0]);
        return 1;
    }

    log_file = fopen(argv[1], "r");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        return 1;
    }

    while (fgets(log_line, MAX_LOG_LINE_LENGTH, log_file)!= NULL) {
        if (num_log_lines >= MAX_NUM_LOG_LINES) {
            printf("Error: Maximum number of log lines reached.\n");
            break;
        }

        log_lines[num_log_lines].log_line = strdup(log_line);
        log_lines[num_log_lines].line_number = num_log_lines + 1;
        log_lines[num_log_lines].num_words = 0;

        token = strtok(log_line, " ");
        while (token!= NULL) {
            log_lines[num_log_lines].num_words++;
            token = strtok(NULL, " ");
        }

        num_log_lines++;
    }

    fclose(log_file);

    printf("Number of log lines: %d\n", num_log_lines);
    for (int i = 0; i < num_log_lines; i++) {
        printf("Line %d: %s\n", log_lines[i].line_number, log_lines[i].log_line);
        printf("Number of words: %d\n", log_lines[i].num_words);
    }

    return 0;
}