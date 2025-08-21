//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LOG_FILE "system.log"
#define KEYWORDS_COUNT 3
#define BUFFER_SIZE 256

// Function to check for keywords in a line
int is_suspicious(const char *line, const char *keywords[], int count) {
    for (int i = 0; i < count; i++) {
        if (strstr(line, keywords[i]) != NULL) {
            return 1; // Suspicious behavior found
        }
    }
    return 0; // No suspicious behavior
}

// Function to process the log file
void process_log_file(const char *file_name) {
    FILE *file = fopen(file_name, "r");
    if (file == NULL) {
        perror("Error opening log file");
        return;
    }

    char buffer[BUFFER_SIZE];
    const char *keywords[KEYWORDS_COUNT] = {"failed", "unauthorized", "denied"};
    
    while (fgets(buffer, BUFFER_SIZE, file) != NULL) {
        if (is_suspicious(buffer, keywords, KEYWORDS_COUNT)) {
            printf("ALERT: Suspicious activity detected: %s", buffer);
        }
    }

    fclose(file);
}

// Main function
int main() {
    printf("Intrusion Detection System\n");
    printf("Monitoring log file: %s\n", LOG_FILE);

    while (1) {
        process_log_file(LOG_FILE);
        printf("Waiting for new log entries...\n");
        
        // Sleep for 5 seconds before re-checking the log file
        sleep(5);
    }

    return 0;
}