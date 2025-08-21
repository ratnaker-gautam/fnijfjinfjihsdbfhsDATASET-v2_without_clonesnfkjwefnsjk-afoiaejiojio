//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the maximum number of lines in the log file
#define MAX_LINES 1000

// Define the maximum length of a line in the log file
#define MAX_LINE_LENGTH 1024

// Define the number of different log levels
#define NUM_LOG_LEVELS 5

// Define the log levels
#define LOG_LEVEL_DEBUG 0
#define LOG_LEVEL_INFO 1
#define LOG_LEVEL_WARNING 2
#define LOG_LEVEL_ERROR 3
#define LOG_LEVEL_FATAL 4

// Define the log level names
static const char *log_level_names[] = {
    "DEBUG",
    "INFO",
    "WARNING",
    "ERROR",
    "FATAL"
};

// Define the log line structure
typedef struct {
    time_t timestamp;
    int log_level;
    char message[MAX_LINE_LENGTH];
} log_line;

// Define the log file structure
typedef struct {
    FILE *file;
    log_line lines[MAX_LINES];
    int num_lines;
} log_file;

// Open a log file
log_file *log_file_open(const char *filename) {
    log_file *log_file = malloc(sizeof(log_file));
    if (log_file == NULL) {
        return NULL;
    }
    log_file->file = fopen(filename, "r");
    if (log_file->file == NULL) {
        free(log_file);
        return NULL;
    }
    log_file->num_lines = 0;
    return log_file;
}

// Close a log file
void log_file_close(log_file *log_file) {
    fclose(log_file->file);
    free(log_file);
}

// Read a log line from a log file
int log_file_read_line(log_file *log_file, log_line *log_line) {
    if (log_file->num_lines >= MAX_LINES) {
        return -1;
    }
    char line[MAX_LINE_LENGTH];
    if (fgets(line, MAX_LINE_LENGTH, log_file->file) == NULL) {
        return -1;
    }
    log_line->timestamp = time(NULL);
    if (sscanf(line, "%d %s %[^\n]", &log_line->log_level, log_line->message, line) != 3) {
        return -1;
    }
    log_file->lines[log_file->num_lines++] = *log_line;
    return 0;
}

// Print a log line
void log_line_print(log_line *log_line) {
    printf("%s %s %s\n", log_level_names[log_line->log_level], ctime(&log_line->timestamp), log_line->message);
}

// Print all log lines in a log file
void log_file_print(log_file *log_file) {
    for (int i = 0; i < log_file->num_lines; i++) {
        log_line_print(&log_file->lines[i]);
    }
}

// Filter log lines by log level
void log_file_filter(log_file *log_file, int log_level) {
    for (int i = 0; i < log_file->num_lines; i++) {
        if (log_file->lines[i].log_level == log_level) {
            log_line_print(&log_file->lines[i]);
        }
    }
}

// Main function
int main(int argc, char **argv) {
    // Open the log file
    log_file *log_file = log_file_open("log.txt");
    if (log_file == NULL) {
        fprintf(stderr, "Error: could not open log file\n");
        return EXIT_FAILURE;
    }

    // Read the log lines from the log file
    log_line log_line;
    while (log_file_read_line(log_file, &log_line) == 0) {
        // Print the log line
        log_line_print(&log_line);
    }

    // Close the log file
    log_file_close(log_file);

    return EXIT_SUCCESS;
}