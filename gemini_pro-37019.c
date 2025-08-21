//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of a log line
#define MAX_LOG_LINE_SIZE 1024

// Define the maximum number of log lines to store
#define MAX_LOG_LINES 1000

// Define the structure of a log line
typedef struct log_line {
    char *line;
    int line_number;
} log_line;

// Define the structure of a log file
typedef struct log_file {
    FILE *file;
    log_line *lines;
    int num_lines;
} log_file;

// Create a new log file
log_file *create_log_file(char *filename) {
    log_file *lf = malloc(sizeof(log_file));
    if (!lf) {
        return NULL;
    }

    lf->file = fopen(filename, "r");
    if (!lf->file) {
        free(lf);
        return NULL;
    }

    lf->lines = malloc(sizeof(log_line) * MAX_LOG_LINES);
    if (!lf->lines) {
        fclose(lf->file);
        free(lf);
        return NULL;
    }

    lf->num_lines = 0;

    return lf;
}

// Read the next log line from a log file
char *read_log_line(log_file *lf) {
    if (!lf || !lf->file) {
        return NULL;
    }

    char *line = malloc(MAX_LOG_LINE_SIZE);
    if (!line) {
        return NULL;
    }

    if (fgets(line, MAX_LOG_LINE_SIZE, lf->file) == NULL) {
        free(line);
        return NULL;
    }

    return line;
}

// Parse a log line into a log_line structure
log_line *parse_log_line(char *line) {
    if (!line) {
        return NULL;
    }

    log_line *ll = malloc(sizeof(log_line));
    if (!ll) {
        return NULL;
    }

    ll->line = strdup(line);
    if (!ll->line) {
        free(ll);
        return NULL;
    }

    ll->line_number = 0;

    return ll;
}

// Add a log line to a log file
void add_log_line(log_file *lf, log_line *ll) {
    if (!lf || !ll) {
        return;
    }

    if (lf->num_lines >= MAX_LOG_LINES) {
        return;
    }

    lf->lines[lf->num_lines++] = *ll;
}

// Print the log lines in a log file
void print_log_lines(log_file *lf) {
    if (!lf) {
        return;
    }

    for (int i = 0; i < lf->num_lines; i++) {
        printf("%d: %s", lf->lines[i].line_number, lf->lines[i].line);
    }
}

// Close a log file
void close_log_file(log_file *lf) {
    if (!lf) {
        return;
    }

    if (lf->file) {
        fclose(lf->file);
    }

    if (lf->lines) {
        for (int i = 0; i < lf->num_lines; i++) {
            free(lf->lines[i].line);
        }
        free(lf->lines);
    }

    free(lf);
}

// Main function
int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    log_file *lf = create_log_file(argv[1]);
    if (!lf) {
        printf("Error creating log file\n");
        return 1;
    }

    char *line;
    while ((line = read_log_line(lf)) != NULL) {
        log_line *ll = parse_log_line(line);
        if (ll) {
            add_log_line(lf, ll);
        }
        free(line);
    }

    print_log_lines(lf);

    close_log_file(lf);

    return 0;
}