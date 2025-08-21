//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define LOG_FILE "system.log" // The log file to monitor
#define BUFFER_SIZE 256       // Buffer size for reading the log file
#define SUSPICIOUS_KEYWORDS 5 // Number of keywords to monitor

// List of suspicious keywords
const char *keywords[SUSPICIOUS_KEYWORDS] = {
    "failed password",
    "unauthorized access",
    "sql injection",
    "malware",
    "root access"
};

// Function to check if any of the keywords are present in the log line
int is_suspicious(char *line) {
    for (int i = 0; i < SUSPICIOUS_KEYWORDS; i++) {
        if (strstr(line, keywords[i]) != NULL) {
            return 1; // Found a suspicious keyword
        }
    }
    return 0; // No suspicious keywords found
}

// Function to monitor the log file for suspicious activity
void monitor_logs() {
    FILE *file = fopen(LOG_FILE, "r");
    if (file == NULL) {
        perror("Could not open log file");
        return;
    }

    char line[BUFFER_SIZE];
    while (fgets(line, sizeof(line), file) != NULL) {
        if (is_suspicious(line)) {
            printf("Suspicious activity detected: %s", line);
        }
    }

    fclose(file);
}

int main() {
    printf("Starting Intrusion Detection System...\n");

    while (1) {
        monitor_logs();
        sleep(10); // Monitor logs every 10 seconds
    }

    return 0;
}