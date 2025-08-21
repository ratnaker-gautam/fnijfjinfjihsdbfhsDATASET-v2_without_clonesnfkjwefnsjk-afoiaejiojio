//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define LOG_LEVEL_COUNT 4

enum log_levels {
    INFO,
    WARNING,
    ERROR,
    DEBUG,
    UNKNOWN
};

const char *log_level_strings[] = {
    "INFO",
    "WARNING",
    "ERROR",
    "DEBUG"
};

// Function to get log level from string
enum log_levels get_log_level(const char *level_str) {
    for (int i = 0; i < LOG_LEVEL_COUNT; i++) {
        if (strcmp(level_str, log_level_strings[i]) == 0) {
            return i;
        }
    }
    return UNKNOWN;
}

// Main log analysis function
void analyze_log_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    int log_counts[LOG_LEVEL_COUNT] = {0};

    // Read the log file line by line
    while (fgets(line, sizeof(line), file)) {
        char *timestamp = strtok(line, " - ");
        char *log_level = strtok(NULL, ": ");
        char *message = strtok(NULL, "\n");

        if (log_level != NULL) {
            enum log_levels level = get_log_level(log_level);
            if (level != UNKNOWN) {
                log_counts[level]++;
            } else {
                log_counts[UNKNOWN]++;
            }
        }
    }

    // Close the file after reading
    fclose(file);

    // Print the summary of log levels
    printf("Log Analysis Summary:\n");
    printf("-----------------------\n");
    printf("INFO: %d\n", log_counts[INFO]);
    printf("WARNING: %d\n", log_counts[WARNING]);
    printf("ERROR: %d\n", log_counts[ERROR]);
    printf("DEBUG: %d\n", log_counts[DEBUG]);
    printf("UNKNOWN: %d\n", log_counts[UNKNOWN]);

    // Calculating total log entries
    int total_entries = 0;
    for (int i = 0; i < LOG_LEVEL_COUNT; i++) {
        total_entries += log_counts[i];
    }

    printf("Total log entries: %d\n", total_entries);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <log_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    analyze_log_file(argv[1]);

    return EXIT_SUCCESS;
}