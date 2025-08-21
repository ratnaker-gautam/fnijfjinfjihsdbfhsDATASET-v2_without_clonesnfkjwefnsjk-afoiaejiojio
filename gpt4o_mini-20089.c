//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define LOG_FILE "sample.log"

typedef struct {
    int info_count;
    int warn_count;
    int error_count;
} LogCounts;

void initialize_counts(LogCounts *counts) {
    counts->info_count = 0;
    counts->warn_count = 0;
    counts->error_count = 0;
}

void analyze_line(const char *line, LogCounts *counts) {
    if (strstr(line, "INFO")) {
        counts->info_count++;
    } else if (strstr(line, "WARN")) {
        counts->warn_count++;
    } else if (strstr(line, "ERROR")) {
        counts->error_count++;
    }
}

void print_summary(const LogCounts *counts) {
    printf("Log Summary:\n");
    printf("INFO: %d\n", counts->info_count);
    printf("WARN: %d\n", counts->warn_count);
    printf("ERROR: %d\n", counts->error_count);
}

void analyze_log_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open log file");
        return;
    }

    LogCounts counts;
    initialize_counts(&counts);

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        analyze_line(line, &counts);
    }

    fclose(file);
    print_summary(&counts);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <log_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    analyze_log_file(argv[1]);
    return 0;
}