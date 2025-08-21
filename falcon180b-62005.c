//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_LINES 1000
#define MAX_LINE_LENGTH 1024

typedef struct {
    char *line;
    int line_num;
} LogLine;

int num_log_lines = 0;
LogLine log_lines[MAX_LOG_LINES];

void add_log_line(char *line, int line_num) {
    if (num_log_lines >= MAX_LOG_LINES) {
        printf("Error: maximum number of log lines reached.\n");
        exit(1);
    }
    log_lines[num_log_lines].line = strdup(line);
    log_lines[num_log_lines].line_num = line_num;
    num_log_lines++;
}

void print_log_lines() {
    printf("Log lines:\n");
    for (int i = 0; i < num_log_lines; i++) {
        printf("%d: %s\n", log_lines[i].line_num, log_lines[i].line);
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    FILE *log_file = fopen("log.txt", "r");
    if (log_file == NULL) {
        printf("Error: could not open log file.\n");
        exit(1);
    }
    int line_num = 1;
    while (fgets(line, MAX_LINE_LENGTH, log_file)!= NULL) {
        int len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') {
            line[len - 1] = '\0';
        }
        add_log_line(line, line_num);
        line_num++;
    }
    fclose(log_file);
    print_log_lines();
    return 0;
}