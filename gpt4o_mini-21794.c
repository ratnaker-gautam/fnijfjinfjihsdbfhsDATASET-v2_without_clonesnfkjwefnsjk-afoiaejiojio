//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_LOG_LEVEL 20

typedef struct {
    int info_count;
    int warning_count;
    int error_count;
} LogStatistics;

void analyze_log_file(const char *file_path, LogStatistics *stats);
void print_statistics(LogStatistics *stats);
void filter_logs(const char *file_path, const char *level);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <log_file_path>\n", argv[0]);
        return EXIT_FAILURE;
    }

    LogStatistics stats = {0, 0, 0};
    analyze_log_file(argv[1], &stats);
    print_statistics(&stats);

    printf("\nFiltering logs with WARNING level:\n");
    filter_logs(argv[1], "WARNING");
    
    return EXIT_SUCCESS;
}

void analyze_log_file(const char *file_path, LogStatistics *stats) {
    FILE *file = fopen(file_path, "r");
    if (!file) {
        perror("Failed to open log file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, "INFO")) {
            stats->info_count++;
        } else if (strstr(line, "WARNING")) {
            stats->warning_count++;
        } else if (strstr(line, "ERROR")) {
            stats->error_count++;
        }
    }

    fclose(file);
}

void print_statistics(LogStatistics *stats) {
    printf("Log Statistics:\n");
    printf("INFO: %d\n", stats->info_count);
    printf("WARNING: %d\n", stats->warning_count);
    printf("ERROR: %d\n", stats->error_count);
}

void filter_logs(const char *file_path, const char *level) {
    FILE *file = fopen(file_path, "r");
    if (!file) {
        perror("Failed to open log file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, level)) {
            printf("%s", line);
        }
    }

    fclose(file);
}