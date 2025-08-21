//MISTRAL-7B DATASET v1.0 Category: Spam Detection System ; Style: thoughtful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define NUM_KEYWORDS 5

const char* keywords[NUM_KEYWORDS] = {"viagra", "levitra", "cialis", "priapism", "erectile"};

int is_spam(const char* message) {
    int keyword_count = 0;
    int line_length = strlen(message);

    for (int i = 0; i < NUM_KEYWORDS; i++) {
        int keyword_length = strlen(keywords[i]);

        // Check if keyword appears as a substring in message
        for (int j = 0; j <= line_length - keyword_length; j++) {
            if (strncmp(message + j, keywords[i], keyword_length) == 0) {
                keyword_count++;
                break;
            }
        }
    }

    // Check for excessive capitalization or exclamation marks
    int num_caps = 0;
    int num_exclamation_marks = 0;

    for (int i = 0; i < line_length; i++) {
        if (isupper(message[i])) {
            num_caps++;
        }
        if (message[i] == '!') {
            num_exclamation_marks++;
        }
    }

    // If message contains more than 3 keywords, excessive capitalization, or excessive exclamation marks, it's considered spam
    return keyword_count > 3 || num_caps > 10 || num_exclamation_marks > 5;
}

int main() {
    char line[MAX_LINE_LENGTH];

    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (is_spam(line)) {
            printf("SPAM DETECTED: %s", line);
        }
    }

    return 0;
}