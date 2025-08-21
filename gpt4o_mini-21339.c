//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_SEVERITY_LENGTH 16

typedef struct {
    char severity[MAX_SEVERITY_LENGTH];
    int count;
} SeverityCount;

void parse_log_line(const char *line, SeverityCount *counts, int *total_lines) {
    char severity[MAX_SEVERITY_LENGTH];
    sscanf(line, "[%*[^]] [%[^]]] %[^\n]", severity);

    for (int i = 0; i < *total_lines; i++) {
        if (strcmp(counts[i].severity, severity) == 0) {
            counts[i].count++;
            return;
        }
    }

    // Add new severity if not found
    strcpy(counts[*total_lines].severity, severity);
    counts[*total_lines].count = 1;
    (*total_lines)++;
}

void print_report(SeverityCount *counts, int total_lines) {
    printf("\n--- Log Summary Report ---\n");
    for (int i = 0; i < total_lines; i++) {
        printf("%s: %d\n", counts[i].severity, counts[i].count);
    }
    printf("--------------------------\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    FILE *log_file = fopen(argv[1], "r");
    if (!log_file) {
        perror("Failed to open log file");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    SeverityCount counts[MAX_LINE_LENGTH];  // Assuming not more than 256 distinct severities
    int total_lines = 0;

    while (fgets(line, sizeof(line), log_file)) {
        parse_log_line(line, counts, &total_lines);
    }

    fclose(log_file);

    print_report(counts, total_lines);

    return 0;
}