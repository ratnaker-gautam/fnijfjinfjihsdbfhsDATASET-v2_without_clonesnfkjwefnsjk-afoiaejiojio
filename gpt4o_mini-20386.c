//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define LOG_FILE "logfile.txt"

// Enumeration for log levels
typedef enum {
    LOG_INFO,
    LOG_WARN,
    LOG_ERROR,
    LOG_UNKNOWN
} LogLevel;

// Structure to store the count of each log level
typedef struct {
    int info_count;
    int warn_count;
    int error_count;
} LogCounts;

// Function to determine the log level from a line
LogLevel get_log_level(const char *line) {
    if (strstr(line, "INFO") != NULL) {
        return LOG_INFO;
    } else if (strstr(line, "WARN") != NULL) {
        return LOG_WARN;
    } else if (strstr(line, "ERROR") != NULL) {
        return LOG_ERROR;
    } else {
        return LOG_UNKNOWN;
    }
}

// Function to count log levels from the log file
LogCounts analyze_logs(const char *filename) {
    FILE *file = fopen(filename, "r");
    LogCounts counts = {0};  // Initialize counts to zero
    char buffer[MAX_LINE_LENGTH];

    if (file == NULL) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        LogLevel level = get_log_level(buffer);
        switch (level) {
            case LOG_INFO:
                counts.info_count++;
                break;
            case LOG_WARN:
                counts.warn_count++;
                break;
            case LOG_ERROR:
                counts.error_count++;
                break;
            default:
                // Unknown log level, skip
                break;
        }
    }

    fclose(file);
    return counts;
}

// Function to print the log analysis results
void print_log_analysis(LogCounts counts) {
    printf("Log Analysis Summary:\n");
    printf("INFO Count: %d\n", counts.info_count);
    printf("WARN Count: %d\n", counts.warn_count);
    printf("ERROR Count: %d\n", counts.error_count);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <log_file_path>\n", argv[0]);
        return EXIT_FAILURE;
    }

    LogCounts counts = analyze_logs(argv[1]);
    print_log_analysis(counts);

    return EXIT_SUCCESS;
}