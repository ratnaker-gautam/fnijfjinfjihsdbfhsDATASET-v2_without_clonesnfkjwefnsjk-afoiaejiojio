//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define ERROR_KEYWORD "ERROR"
#define WARNING_KEYWORD "WARNING"

typedef struct {
    int error_count;
    int warning_count;
    int total_lines;
} LogStats;

void initialize_stats(LogStats *stats) {
    if (stats == NULL) {
        fprintf(stderr, "Invalid stats pointer\n");
        exit(EXIT_FAILURE);
    }
    stats->error_count = 0;
    stats->warning_count = 0;
    stats->total_lines = 0;
}

void analyze_log_line(const char *line, LogStats *stats) {
    if (line == NULL || stats == NULL) {
        fprintf(stderr, "Invalid line or stats pointer in analyze_log_line\n");
        return;
    }
    
    // Increment total lines
    stats->total_lines++;

    // Check for errors
    if (strstr(line, ERROR_KEYWORD) != NULL) {
        stats->error_count++;
    }
    
    // Check for warnings
    if (strstr(line, WARNING_KEYWORD) != NULL) {
        stats->warning_count++;
    }
}

void print_log_statistics(const LogStats *stats) {
    if (stats == NULL) {
        fprintf(stderr, "Invalid stats pointer in print_log_statistics\n");
        return;
    }

    printf("Log Statistics:\n");
    printf("Total Lines: %d\n", stats->total_lines);
    printf("Error Count: %d\n", stats->error_count);
    printf("Warning Count: %d\n", stats->warning_count);
}

void process_log_file(const char *filename, LogStats *stats) {
    if (filename == NULL || stats == NULL) {
        fprintf(stderr, "Invalid filename or stats pointer in process_log_file\n");
        exit(EXIT_FAILURE);
    }
    
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening log file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        analyze_log_line(line, stats);
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <log_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    LogStats stats;
    initialize_stats(&stats);

    process_log_file(argv[1], &stats);
    print_log_statistics(&stats);

    return 0;
}