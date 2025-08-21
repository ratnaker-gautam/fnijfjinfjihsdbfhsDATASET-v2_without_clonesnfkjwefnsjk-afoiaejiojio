//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define WORD_LENGTH 20

typedef struct {
    char word[WORD_LENGTH];
    int count;
} WordCount;

int compare(const void *a, const void *b) {
    return strcmp((char *)a, (char *)b);
}

int main() {
    char input[100000];
    char word[WORD_LENGTH];
    char *token;
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i;

    // Prompt user for input
    printf("Enter text to count words: ");
    fgets(input, 100000, stdin);

    // Remove trailing newline character
    input[strcspn(input, "\n")] = '\0';

    // Convert input to lowercase
    for (i = 0; input[i]!= '\0'; i++) {
        input[i] = tolower(input[i]);
    }

    // Tokenize input into words
    token = strtok(input, " \t\r\n\f\v.,!?;:\"'");
    while (token!= NULL) {
        strncpy(word, token, WORD_LENGTH);
        word[WORD_LENGTH-1] = '\0';

        // Check if word is already in array
        for (i = 0; i < numWords; i++) {
            if (strcmp(word, words[i].word) == 0) {
                words[i].count++;
                break;
            }
        }

        // Add new word to array if not found
        if (i == numWords) {
            strncpy(words[numWords].word, word, WORD_LENGTH);
            words[numWords].word[WORD_LENGTH-1] = '\0';
            words[numWords].count = 1;
            numWords++;
        }

        token = strtok(NULL, " \t\r\n\f\v.,!?;:\"'");
    }

    // Sort words by count in descending order
    qsort(words, numWords, sizeof(WordCount), compare);

    // Print word count
    printf("Word Count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}