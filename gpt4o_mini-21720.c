//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFreq;

int compare(const void *a, const void *b) {
    return ((WordFreq *)b)->count - ((WordFreq *)a)->count; // Sort in descending order
}

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int is_word_char(char c) {
    return (isalpha(c) || c == '-' || c == '\'');
}

int main() {
    char input[10000]; // Big enough to hold user input
    WordFreq words[MAX_WORDS]; // Array to hold unique words
    int word_count = 0;

    printf("Welcome to the Exciting C Word Frequency Counter!\n");
    printf("Type your text (end with EOF, typically Ctrl+D on UNIX):\n");

    // Read user input until EOF
    while (fgets(input, sizeof(input), stdin)) {
        char *token = strtok(input, " \n");
        while (token) {
            // Process the token
            char processed_word[MAX_WORD_LENGTH];
            int j = 0;

            // Filter out non-word characters
            for (int i = 0; token[i]; i++) {
                if (is_word_char(token[i]) && j < MAX_WORD_LENGTH - 1) {
                    processed_word[j++] = token[i];
                }
            }
            processed_word[j] = '\0'; // Null-terminate the string

            // Transform to lowercase for uniformity
            to_lowercase(processed_word);

            // Check if the word is new or update its count
            int found = 0;
            for (int i = 0; i < word_count; i++) {
                if (strcmp(words[i].word, processed_word) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }
            // If it's a new word, add it to the list
            if (!found && word_count < MAX_WORDS) {
                strcpy(words[word_count].word, processed_word);
                words[word_count].count = 1;
                word_count++;
            }

            // Move to the next token
            token = strtok(NULL, " \n");
        }
    }

    // Sorting the words by frequency
    qsort(words, word_count, sizeof(WordFreq), compare);

    // Display the results
    printf("\n*** Word Frequency Results ***\n");
    printf("Word\t\tFrequency\n");
    printf("----------------------------\n");
    for (int i = 0; i < word_count; i++) {
        printf("%-15s %d\n", words[i].word, words[i].count);
    }

    return 0;
}