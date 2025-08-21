//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <regex.h>

// Define spam patterns
char *patterns[] = {
    "FREE MONEY",
    "WIN A PRIZE",
    "CLICK HERE",
    "URGENT",
    "DON'T MISS OUT",
    ".{3} or more repetitions of a character",
    ".{5} or more consecutive digits",
    "https?://[a-z0-9.-]+/[a-z0-9.-]+",
    "mailto:[a-z0-9.-]+@[a-z0-9.-]+\\.[a-z]{2,3}",
    "Subject: .+",
    "To: .+",
    "From: .+",
    "Date: .+",
    "Message-ID: .+"
};

// Compile regular expressions
regex_t regexes[sizeof(patterns) / sizeof(char *)];

int main() {
    // Initialize regular expressions
    for (int i = 0; i < sizeof(patterns) / sizeof(char *); i++) {
        if (regcomp(&regexes[i], patterns[i], REG_ICASE | REG_NOSUB) != 0) {
            fprintf(stderr, "Error compiling regular expression: %s\n", patterns[i]);
            return 1;
        }
    }

    // Read input
    char *line = NULL;
    size_t len = 0;
    ssize_t read;

    while ((read = getline(&line, &len, stdin)) != -1) {
        // Check for spam patterns
        for (int i = 0; i < sizeof(patterns) / sizeof(char *); i++) {
            if (regexec(&regexes[i], line, 0, NULL, 0) == 0) {
                // Spam detected
                printf("Spam detected: %s\n", patterns[i]);
                break;
            }
        }
    }

    // Free memory
    for (int i = 0; i < sizeof(patterns) / sizeof(char *); i++) {
        regfree(&regexes[i]);
    }
    free(line);

    return 0;
}