//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define LOG_FILE "system.log"
#define BUFFER_SIZE 256
#define MAX_PATTERNS 10
#define MAX_PATTERN_LENGTH 50

// Function to check if the log entry contains any suspicious pattern
int check_patterns(const char *log_entry, char patterns[][MAX_PATTERN_LENGTH], int pattern_count) {
    for (int i = 0; i < pattern_count; i++) {
        if (strstr(log_entry, patterns[i]) != NULL) {
            return 1; // Pattern found
        }
    }
    return 0; // No pattern found
}

// Function to monitor the log file for suspicious entries
void monitor_log(const char *log_file, char patterns[][MAX_PATTERN_LENGTH], int pattern_count) {
    FILE *file;
    char log_entry[BUFFER_SIZE];

    // Open the log file for reading
    if ((file = fopen(log_file, "r")) == NULL) {
        perror("Error opening log file");
        exit(EXIT_FAILURE);
    }

    // Move the file pointer to the end for monitoring
    fseek(file, 0, SEEK_END);

    while (1) {
        // Read a new line from the log file
        if (fgets(log_entry, BUFFER_SIZE, file) != NULL) {
            // Check for suspicious patterns
            if (check_patterns(log_entry, patterns, pattern_count)) {
                printf("Suspicious activity detected: %s", log_entry);
            }
        } else {
            // If no new line, wait for a second
            sleep(1);
        }
    }

    // Close the file (though this point will never be reached in this loop)
    fclose(file);
}

int main() {
    // Define some patterns to look for
    char patterns[MAX_PATTERNS][MAX_PATTERN_LENGTH] = {
        "failed password",
        "unauthorized access",
        "invalid user",
        "intrusion detected",
        "root access",
        "file modification",
        "system reboot",
        "suspicious process",
        "malware detected",
        "suspicious IP"
    };

    int pattern_count = 10; // Number of patterns defined 

    // Call the log monitoring function
    monitor_log(LOG_FILE, patterns, pattern_count);

    return 0;
}