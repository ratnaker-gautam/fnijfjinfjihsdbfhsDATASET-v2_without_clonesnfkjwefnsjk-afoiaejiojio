//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int is_valid_word_char(char c) {
    return isalnum(c) || c == '\''; // allow letters, numbers, and apostrophes
}

void print_word_frequencies(WordFrequency *wordFreq, int totalWords) {
    printf("\nWord Frequencies:\n");
    printf("------------------\n");
    for (int i = 0; i < totalWords; i++) {
        if (wordFreq[i].count > 0) {
            printf("%-20s : %d\n", wordFreq[i].word, wordFreq[i].count);
        }
    }
}

int main() {
    char input[5000];
    WordFrequency wordFreq[MAX_WORDS];
    int totalWords = 0;

    printf("Enter text (press Ctrl+D to end):\n"); // Ctrl+D (Linux) to signal end
    while (fgets(input, sizeof(input), stdin)) {
        char *token = strtok(input, " \n\t,.!?;:\"()[]{}");
        
        while (token != NULL) {
            // Convert to lowercase
            to_lowercase(token);

            // Check if the token is a valid word
            if (strlen(token) > 0 && is_valid_word_char(token[0])) {
                // Check if the word already exists in the array
                int found = 0;
                for (int i = 0; i < totalWords; i++) {
                    if (strcmp(wordFreq[i].word, token) == 0) {
                        wordFreq[i].count++;
                        found = 1;
                        break;
                    }
                }
                // If not found, add it as a new word
                if (!found && totalWords < MAX_WORDS) {
                    strcpy(wordFreq[totalWords].word, token);
                    wordFreq[totalWords].count = 1;
                    totalWords++;
                }
            }
            token = strtok(NULL, " \n\t,.!?;:\"()[]{}");
        }
    }

    print_word_frequencies(wordFreq, totalWords);

    return 0;
}