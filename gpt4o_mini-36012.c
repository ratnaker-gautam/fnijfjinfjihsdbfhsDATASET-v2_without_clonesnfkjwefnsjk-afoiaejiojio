//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>

#define MAX_LINES 100
#define MAX_LENGTH 256
#define SPAM_KEYWORDS 5

const char* spam_keywords[SPAM_KEYWORDS] = {
    "buy now",
    "limited time",
    "click here",
    "free",
    "win a prize"
};

int is_spam(const char *line) {
    for (int i = 0; i < SPAM_KEYWORDS; i++) {
        if (strstr(line, spam_keywords[i]) != NULL) {
            return 1; // Spam detected
        }
    }
    return 0; // No spam found
}

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int main() {
    char lines[MAX_LINES][MAX_LENGTH];
    int line_count = 0;
    int spam_count = 0;
    int non_spam_count = 0;

    printf("Welcome to the Spam Detection System!\n");
    printf("Enter lines of text (Type 'END' to finish input):\n");

    // Read input lines
    while (line_count < MAX_LINES) {
        fgets(lines[line_count], MAX_LENGTH, stdin);
        
        // Check for termination command
        if (strncmp(lines[line_count], "END", 3) == 0) {
            break;
        }

        // Convert to lowercase
        to_lowercase(lines[line_count]);

        // Increment line count
        line_count++;
    }

    // Analyze each line for spam
    for (int i = 0; i < line_count; i++) {
        if (is_spam(lines[i])) {
            spam_count++;
        } else {
            non_spam_count++;
        }
    }

    // Output results
    printf("\nAnalysis Complete!\n");
    printf("Total Lines: %d\n", line_count);
    printf("Spam Lines Detected: %d\n", spam_count);
    printf("Non-Spam Lines: %d\n", non_spam_count);

    // Display identified spam lines
    printf("\nIdentified Spam Lines:\n");
    for (int i = 0; i < line_count; i++) {
        if (is_spam(lines[i])) {
            printf("  - %s", lines[i]);
        }
    }

    printf("\nThank you for using the Spam Detection System!\n");
    return 0;
}