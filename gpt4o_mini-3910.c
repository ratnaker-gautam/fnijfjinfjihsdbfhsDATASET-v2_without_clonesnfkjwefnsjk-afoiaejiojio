//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define LOG_FILE "system.log"
#define BUFFER_SIZE 256
#define NUM_KEYWORDS 3

// Keywords to look for in the log file
const char *keywords[NUM_KEYWORDS] = {
    "ERROR",
    "FAIL",
    "unauthorized"
};

// Function to check whether a line contains any of the keywords
int contains_keyword(const char *line) {
    for (int i = 0; i < NUM_KEYWORDS; i++) {
        if (strstr(line, keywords[i]) != NULL) {
            return 1; // Found a keyword
        }
    }
    return 0; // No keywords found
}

// Function to monitor the log file for changes
void monitor_log_file(const char *filename) {
    FILE *file;
    char buffer[BUFFER_SIZE];
    long last_size = 0;

    while (1) {
        file = fopen(filename, "r");
        if (file == NULL) {
            perror("Failed to open log file");
            exit(EXIT_FAILURE);
        }

        // Move to the end of the file
        fseek(file, 0, SEEK_END);
        long current_size = ftell(file);

        // If the file has grown, check the new lines
        if (current_size > last_size) {
            fseek(file, last_size, SEEK_SET);
            while (fgets(buffer, BUFFER_SIZE, file) != NULL) {
                if (contains_keyword(buffer)) {
                    printf("Alert: Suspicious activity detected: %s", buffer);
                }
            }
            last_size = current_size; // Update the last size
        }

        fclose(file);
        sleep(1); // Check every second
    }
}

int main() {
    printf("Grateful Intrusion Detection System Monitoring Started...\n");
    printf("Monitoring '%s' for suspicious activity...\n", LOG_FILE);
    
    monitor_log_file(LOG_FILE);
    
    return 0;
}