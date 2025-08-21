//Falcon-180B DATASET v1.0 Category: Text processing ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    char input[MAX_WORD_LENGTH];
    char *token;
    WordCount words[MAX_WORDS];
    int numWords = 0;

    printf("Enter a string: ");
    fgets(input, MAX_WORD_LENGTH, stdin);

    // Remove newline character
    input[strcspn(input, "\n")] = '\0';

    // Tokenize input string
    token = strtok(input, " \t\n\r\f\v");
    while (token!= NULL) {
        // Convert token to lowercase
        for (int i = 0; i < strlen(token); i++) {
            token[i] = tolower(token[i]);
        }

        // Check if word is already in array
        WordCount *word = bsearch(token, words, numWords, sizeof(WordCount), compareWords);
        if (word!= NULL) {
            word->count++;
        } else {
            // Add new word to array
            if (numWords >= MAX_WORDS) {
                printf("Error: Maximum number of words reached.\n");
                return 1;
            }

            strcpy(word->word, token);
            word->count = 1;
            numWords++;
        }

        token = strtok(NULL, " \t\n\r\f\v");
    }

    // Sort words alphabetically
    qsort(words, numWords, sizeof(WordCount), compareWords);

    // Print word count
    printf("Word count:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}