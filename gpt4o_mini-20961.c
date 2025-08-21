//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: surprised
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LOG_LINES 1000
#define MAX_LINE_LENGTH 256

void load_logs(const char *filename, char logs[MAX_LOG_LINES][MAX_LINE_LENGTH], int *line_count) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Failed to open log file");
        exit(EXIT_FAILURE);
    }

    *line_count = 0;
    while (fgets(logs[*line_count], MAX_LINE_LENGTH, file) != NULL) {
        (*line_count)++;
        if (*line_count >= MAX_LOG_LINES) {
            break;
        }
    }
    fclose(file);
}

void detect_intrusions(char logs[MAX_LOG_LINES][MAX_LINE_LENGTH], int line_count) {
    const char *patterns[] = {
        "failed password",
        "unauthorized access",
        "invalid user",
        "possible intrusion",
        "error opening",
        "suspicious activity"
    };
    int num_patterns = sizeof(patterns) / sizeof(patterns[0]);
    
    printf("\n***** Intrusion Detection System *****\n");
    for (int i = 0; i < line_count; i++) {
        for (int j = 0; j < num_patterns; j++) {
            if (strstr(logs[i], patterns[j]) != NULL) {
                printf("ALERT: Detected potential intrusion in log: %s", logs[i]);
                break; // Skip to next log after detecting the first pattern
            }
        }
    }
    printf("***** End of Detection *****\n");
}

void log_report(const char *output_file, char logs[MAX_LOG_LINES][MAX_LINE_LENGTH], int line_count) {
    FILE *file = fopen(output_file, "w");
    if (file == NULL) {
        perror("Failed to open output log file");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < line_count; i++) {
        fprintf(file, "%s", logs[i]);
    }
    fclose(file);

    printf("\nReport has been saved to %s\n", output_file);
}

int main(int argc, char *argv[]) {
    printf("Welcome to the C-based Intrusion Detection System!\n");

    if (argc != 3) {
        printf("Usage: %s <log_file> <output_report>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char logs[MAX_LOG_LINES][MAX_LINE_LENGTH];
    int line_count;

    load_logs(argv[1], logs, &line_count);
    detect_intrusions(logs, line_count);
    log_report(argv[2], logs, line_count);

    return EXIT_SUCCESS;
}