//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: calm
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LOG_SIZE 1024
#define MAX_LINE_SIZE 256

void log_analysis(const char* log_file_path) {
    FILE* log_file = fopen(log_file_path, "r");
    if (!log_file) {
        printf("Error opening log file: %s\n", log_file_path);
        return;
    }

    char line[MAX_LINE_SIZE];
    char* line_ptr = line;
    int line_count = 0;

    while (fgets(line, MAX_LINE_SIZE, log_file) != NULL) {
        line_ptr = line;
        line_count++;

        // Check if the line is a error message
        if (strstr(line, "Error:") != NULL) {
            printf("Error message: %s\n", line);
        }

        // Check if the line is a warning message
        else if (strstr(line, "Warning:") != NULL) {
            printf("Warning message: %s\n", line);
        }

        // Check if the line is an informational message
        else if (strstr(line, "Info:") != NULL) {
            printf("Info message: %s\n", line);
        }

        // Check if the line is a debug message
        else if (strstr(line, "Debug:") != NULL) {
            printf("Debug message: %s\n", line);
        }
    }

    fclose(log_file);
}

int main() {
    log_analysis("example.log");
    return 0;
}