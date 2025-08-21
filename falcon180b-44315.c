//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_LINES 1000
#define MAX_LINE_LENGTH 2048

typedef struct {
    char *line;
    int line_num;
} LogLine;

int main() {
    FILE *log_file;
    LogLine log_lines[MAX_LOG_LINES];
    int num_lines = 0;

    // Open the log file
    log_file = fopen("logfile.txt", "r");
    if (log_file == NULL) {
        printf("Error opening log file.\n");
        return 1;
    }

    // Read each line of the log file
    char line[MAX_LINE_LENGTH];
    int line_num = 1;
    while (fgets(line, MAX_LINE_LENGTH, log_file)!= NULL) {
        LogLine *new_line = &log_lines[num_lines++];
        new_line->line = strdup(line);
        new_line->line_num = line_num;
        line_num++;
    }

    // Close the log file
    fclose(log_file);

    // Analyze the log file
    int num_errors = 0;
    int num_warnings = 0;
    for (int i = 0; i < num_lines; i++) {
        LogLine *line = &log_lines[i];
        if (strstr(line->line, "ERROR")!= NULL) {
            num_errors++;
        } else if (strstr(line->line, "WARNING")!= NULL) {
            num_warnings++;
        }
    }

    // Print the analysis results
    printf("Number of lines: %d\n", num_lines);
    printf("Number of errors: %d\n", num_errors);
    printf("Number of warnings: %d\n", num_warnings);

    // Free the memory used by the log lines
    for (int i = 0; i < num_lines; i++) {
        free(log_lines[i].line);
    }

    return 0;
}