//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LOG_FILE "system.log"
#define MAX_LINE_LENGTH 256
#define NUM_PATTERNS 5

// List of suspicious patterns to monitor
const char *patterns[NUM_PATTERNS] = {
    "Failed password",
    "authentication failure",
    "unexpected token",
    "segfault",
    "unauthorized access"
};

// Function to check for suspicious patterns in a given line
int contains_suspicious_pattern(const char *line) {
    for (int i = 0; i < NUM_PATTERNS; i++) {
        if (strstr(line, patterns[i]) != NULL) {
            return 1; // Suspicious pattern found
        }
    }
    return 0; // No suspicious patterns found
}

// Function to analyze log file for suspicious activities
void analyze_log_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open log file %s\n", filename);
        return;
    }

    char line[MAX_LINE_LENGTH];
    int line_number = 0;
    int alert_count = 0;

    while (fgets(line, sizeof(line), file) != NULL) {
        line_number++;
        if (contains_suspicious_pattern(line)) {
            printf("ALERT: Suspicious activity detected on line %d: %s", line_number, line);
            alert_count++;
        }
    }

    if (alert_count == 0) {
        printf("No suspicious activity detected in the log file.\n");
    } else {
        printf("Total alerts: %d\n", alert_count);
    }

    fclose(file);
}

// Main function
int main() {
    printf("Intrusion Detection System\n");
    printf("Monitoring log file: %s\n", LOG_FILE);
    analyze_log_file(LOG_FILE);
    return 0;
}