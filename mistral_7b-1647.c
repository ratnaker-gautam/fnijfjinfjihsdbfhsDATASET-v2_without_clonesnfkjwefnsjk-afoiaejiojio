//MISTRAL-7B DATASET v1.0 Category: Spam Detection System ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LINE 256
#define WORD_LENGTH 32
#define NUM_RULES 10

// Rule structure
typedef struct {
    char word[WORD_LENGTH];
    int threshold;
} Rule;

Rule rules[NUM_RULES] = {
    {"hello", 4},
    {"spam", 2},
    {"viagra", 1},
    {"money", 3},
    {"free", 2},
    {"offer", 2},
    {"win", 1},
    {"prize", 1},
    {"order", 2},
    {"buy", 1}
};

bool is_spam(char line[MAX_LINE]) {
    int word_count = 0;
    char words[NUM_RULES][WORD_LENGTH];
    int total_threshold = 0;

    // Tokenize the line into words
    char *token = strtok(line, " .,;:!?()[]{}<>\"'");
    while (token != NULL) {
        strcpy(words[word_count++], token);
        token = strtok(NULL, " .,;:!?()[]{}<>\"'");
    }

    // Check each rule against the words
    for (int i = 0; i < word_count; i++) {
        for (int j = 0; j < NUM_RULES; j++) {
            if (strcmp(words[i], rules[j].word) == 0) {
                total_threshold += rules[j].threshold;
                break;
            }
        }
    }

    // If the total threshold exceeds a certain value, consider the message spam
    if (total_threshold > NUM_RULES * 2) {
        return true;
    }

    return false;
}

int main() {
    char input[MAX_LINE];

    printf("Enter a line: ");
    fgets(input, MAX_LINE, stdin);

    if (is_spam(input)) {
        printf("SPAM DETECTED!\n");
    } else {
        printf("This message is safe.\n");
    }

    return 0;
}