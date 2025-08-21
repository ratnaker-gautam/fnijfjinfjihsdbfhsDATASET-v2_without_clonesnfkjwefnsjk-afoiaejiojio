//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_LOG_LINES 1000
#define MAX_LOG_LINE_LENGTH 256

// Struct to hold a log line
typedef struct {
    time_t timestamp;
    char message[MAX_LOG_LINE_LENGTH];
} LogLine;

// Function to compare two log lines
int compare_log_lines(const void *a, const void *b) {
    const LogLine *log_line_a = (const LogLine *)a;
    const LogLine *log_line_b = (const LogLine *)b;

    if (log_line_a->timestamp > log_line_b->timestamp) {
        return 1;
    } else if (log_line_a->timestamp < log_line_b->timestamp) {
        return -1;
    } else {
        return 0;
    }
}

// Function to read log file into memory
int read_log_file(const char *filename, LogLine *log_lines, int max_lines) {
    FILE *file;
    char line[MAX_LOG_LINE_LENGTH];
    int num_lines = 0;

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open log file %s\n", filename);
        return -1;
    }

    while (fgets(line, MAX_LOG_LINE_LENGTH, file)!= NULL) {
        if (num_lines >= max_lines) {
            printf("Warning: Reached maximum number of log lines (%d)\n", max_lines);
            break;
        }

        LogLine log_line;
        strptime(line, "%Y-%m-%d %T", &log_line.timestamp);
        strcpy(log_line.message, line);

        log_lines[num_lines] = log_line;
        num_lines++;
    }

    fclose(file);
    return num_lines;
}

// Function to print log lines in reverse chronological order
void print_log_lines(LogLine *log_lines, int num_lines) {
    qsort(log_lines, num_lines, sizeof(LogLine), compare_log_lines);

    for (int i = num_lines - 1; i >= 0; i--) {
        printf("%s - %s\n", ctime(&log_lines[i].timestamp), log_lines[i].message);
    }
}

int main() {
    LogLine log_lines[MAX_LOG_LINES];
    int num_lines = read_log_file("example.log", log_lines, MAX_LOG_LINES);

    if (num_lines > 0) {
        print_log_lines(log_lines, num_lines);
    } else {
        printf("No log lines found in file.\n");
    }

    return 0;
}