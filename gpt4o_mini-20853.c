//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_PATTERN_LENGTH 32
#define MAX_PATTERNS 10

// Function to check if a line contains any of the suspicious patterns
int containsSuspiciousPattern(const char *line, const char patterns[MAX_PATTERNS][MAX_PATTERN_LENGTH], int patternCount) {
    for (int i = 0; i < patternCount; i++) {
        if (strstr(line, patterns[i]) != NULL) {
            return 1; // Found a suspicious pattern
        }
    }
    return 0; // No suspicious patterns found
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1; // Exit if the number of arguments is not correct
    }

    const char *logFile = argv[1];
    FILE *file = fopen(logFile, "r");
    
    if (file == NULL) {
        perror("Error opening log file");
        return 1; // Return with error if file can't be opened
    }

    // Define some suspicious patterns
    char patterns[MAX_PATTERNS][MAX_PATTERN_LENGTH] = {
        "failed password", 
        "root",
        "unauthorized",
        "exploit",
        "wget",
        "curl",
        "tcp",
        "ssh",
        "login",
        "brute force"
    };

    char line[MAX_LINE_LENGTH];
    int suspiciousCount = 0;

    // Read the log file line by line
    while (fgets(line, sizeof(line), file) != NULL) {
        if (containsSuspiciousPattern(line, patterns, MAX_PATTERNS)) {
            printf("Suspicious activity detected: %s", line);
            suspiciousCount++;
        }
    }

    if (suspiciousCount == 0) {
        printf("No suspicious activity detected.\n");
    } else {
        printf("Total suspicious activities found: %d\n", suspiciousCount);
    }

    fclose(file); // Close the log file
    return 0; // Return successfully
}