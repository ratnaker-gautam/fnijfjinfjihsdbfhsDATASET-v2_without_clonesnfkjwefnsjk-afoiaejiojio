//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_KEYWORDS 10

// Function to check if a line contains any suspicious keywords
int contains_suspicious_keyword(const char *line, const char *keywords[], int num_keywords) {
    for (int i = 0; i < num_keywords; i++) {
        if (strstr(line, keywords[i]) != NULL) {
            return 1; // Suspicious keyword found
        }
    }
    return 0; // No suspicious keywords found
}

// Function to monitor a log file for suspicious activity
void monitor_log_file(const char *log_file_path, const char *keywords[], int num_keywords) {
    FILE *file = fopen(log_file_path, "r");
    if (file == NULL) {
        perror("Failed to open log file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    int line_number = 0;
    while (fgets(line, sizeof(line), file)) {
        line_number++;
        if (contains_suspicious_keyword(line, keywords, num_keywords)) {
            printf("Suspicious activity detected on line %d: %s", line_number, line);
        }
    }

    fclose(file);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <log_file_path>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *keywords[MAX_KEYWORDS] = {
        "fail",
        "error",
        "denied",
        "unauthorized",
        "attack",
        "suspicious",
        "breach",
        "malware",
        "hacked",
        "intrusion"
    };

    int num_keywords = sizeof(keywords) / sizeof(keywords[0]);

    printf("Monitoring log file: %s\n", argv[1]);
    monitor_log_file(argv[1], keywords, num_keywords);

    return 0;
}