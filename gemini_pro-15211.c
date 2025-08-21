//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of a log line.
#define MAX_LOG_LINE_SIZE 1024

// Define the maximum number of log lines to store in memory.
#define MAX_LOG_LINES 1000

// Define the structure of a log line.
typedef struct log_line {
    char *line;
    size_t line_size;
} log_line;

// Define the structure of a log file.
typedef struct log_file {
    FILE *file;
    log_line *lines;
    size_t num_lines;
} log_file;

// Create a new log file.
log_file *log_file_new(const char *filename) {
    log_file *lf = malloc(sizeof(log_file));
    if (lf == NULL) {
        return NULL;
    }

    lf->file = fopen(filename, "r");
    if (lf->file == NULL) {
        free(lf);
        return NULL;
    }

    lf->lines = malloc(sizeof(log_line) * MAX_LOG_LINES);
    if (lf->lines == NULL) {
        fclose(lf->file);
        free(lf);
        return NULL;
    }

    lf->num_lines = 0;

    return lf;
}

// Free a log file.
void log_file_free(log_file *lf) {
    if (lf == NULL) {
        return;
    }

    if (lf->file != NULL) {
        fclose(lf->file);
    }

    if (lf->lines != NULL) {
        for (size_t i = 0; i < lf->num_lines; i++) {
            free(lf->lines[i].line);
        }
        free(lf->lines);
    }

    free(lf);
}

// Read a log file into memory.
int log_file_read(log_file *lf) {
    if (lf == NULL) {
        return -1;
    }

    char line[MAX_LOG_LINE_SIZE];
    while (fgets(line, MAX_LOG_LINE_SIZE, lf->file) != NULL) {
        size_t line_size = strlen(line);
        if (line_size > 0) {
            lf->lines[lf->num_lines].line = malloc(line_size + 1);
            if (lf->lines[lf->num_lines].line == NULL) {
                return -1;
            }
            strcpy(lf->lines[lf->num_lines].line, line);
            lf->lines[lf->num_lines].line_size = line_size;
            lf->num_lines++;
        }
    }

    return 0;
}

// Print a log file to the console.
void log_file_print(log_file *lf) {
    if (lf == NULL) {
        return;
    }

    for (size_t i = 0; i < lf->num_lines; i++) {
        printf("%s", lf->lines[i].line);
    }
}

// Search a log file for a given string.
int log_file_search(log_file *lf, const char *string) {
    if (lf == NULL || string == NULL) {
        return -1;
    }

    for (size_t i = 0; i < lf->num_lines; i++) {
        if (strstr(lf->lines[i].line, string) != NULL) {
            return 0;
        }
    }

    return -1;
}

// Example of how to use the log file functions.
int main(void) {
    log_file *lf = log_file_new("log.txt");
    if (lf == NULL) {
        printf("Error opening log file.\n");
        return -1;
    }

    int result = log_file_read(lf);
    if (result != 0) {
        printf("Error reading log file.\n");
        log_file_free(lf);
        return -1;
    }

    log_file_print(lf);

    result = log_file_search(lf, "error");
    if (result == 0) {
        printf("The string \"error\" was found in the log file.\n");
    } else {
        printf("The string \"error\" was not found in the log file.\n");
    }

    log_file_free(lf);

    return 0;
}