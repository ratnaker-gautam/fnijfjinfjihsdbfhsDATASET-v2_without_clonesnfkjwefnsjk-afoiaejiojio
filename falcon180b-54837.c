//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_LINE_LENGTH 1024
#define MAX_LOG_LINES 1000

typedef struct {
    char *line;
    int line_number;
} LogLine;

LogLine log_lines[MAX_LOG_LINES];
int num_log_lines = 0;

void add_log_line(char *line, int line_number) {
    if (num_log_lines >= MAX_LOG_LINES) {
        printf("Error: Maximum number of log lines reached.\n");
        return;
    }

    log_lines[num_log_lines].line = strdup(line);
    log_lines[num_log_lines].line_number = line_number;

    num_log_lines++;
}

void print_log_lines() {
    for (int i = 0; i < num_log_lines; i++) {
        printf("%d: %s\n", log_lines[i].line_number, log_lines[i].line);
    }
}

void free_log_lines() {
    for (int i = 0; i < num_log_lines; i++) {
        free(log_lines[i].line);
    }

    num_log_lines = 0;
}

int main() {
    FILE *log_file = fopen("my_log_file.txt", "r");

    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        return 1;
    }

    char log_line[MAX_LOG_LINE_LENGTH];
    int line_number = 1;

    while (fgets(log_line, MAX_LOG_LINE_LENGTH, log_file)!= NULL) {
        add_log_line(log_line, line_number);
        line_number++;
    }

    fclose(log_file);

    print_log_lines();

    free_log_lines();

    return 0;
}