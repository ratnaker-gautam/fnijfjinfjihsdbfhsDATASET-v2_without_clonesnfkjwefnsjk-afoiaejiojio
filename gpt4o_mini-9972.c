//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define LOG_FILE "application.log"

void analyze_log(const char *filename);
void print_summary(int error_count, int warn_count, int info_count);
void init_counts(int *error_count, int *warn_count, int *info_count);

int main() {
    printf("Welcome to Log Analyzer!\n");
    printf("Analyzing log file: %s\n", LOG_FILE);

    analyze_log(LOG_FILE);

    printf("Thanks for using Log Analyzer! Bye!\n");
    return 0;
}

void analyze_log(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open file %s for reading.\n", filename);
        return;
    }

    int error_count, warn_count, info_count;
    init_counts(&error_count, &warn_count, &info_count);

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, "ERROR")) {
            error_count++;
        } else if (strstr(line, "WARN")) {
            warn_count++;
        } else if (strstr(line, "INFO")) {
            info_count++;
        }
    }

    fclose(file);
    print_summary(error_count, warn_count, info_count);
}

void print_summary(int error_count, int warn_count, int info_count) {
    printf("\n--- Log Summary ---\n");
    printf("Total ERROR entries: %d\n", error_count);
    printf("Total WARN entries: %d\n", warn_count);
    printf("Total INFO entries: %d\n", info_count);
    printf("--- End of Summary ---\n");
}

void init_counts(int *error_count, int *warn_count, int *info_count) {
    *error_count = 0;
    *warn_count = 0;
    *info_count = 0;
}