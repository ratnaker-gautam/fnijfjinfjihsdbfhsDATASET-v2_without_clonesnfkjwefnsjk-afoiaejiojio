//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    const WordCount *wc1 = a;
    const WordCount *wc2 = b;
    return strcmp(wc1->word, wc2->word);
}

int main() {
    char input[1000];
    char word[MAX_WORD_LENGTH];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i, j;

    // Read input from user
    printf("Enter the text to spell check:\n");
    fgets(input, sizeof(input), stdin);

    // Tokenize input into words
    char *token = strtok(input, ",.!?;:");
    while (token!= NULL) {
        // Convert word to lowercase
        for (i = 0; i < strlen(token); i++) {
            token[i] = tolower(token[i]);
        }

        // Check if word is already in array
        for (j = 0; j < numWords; j++) {
            if (strcmp(token, words[j].word) == 0) {
                words[j].count++;
                break;
            }
        }

        // Add new word to array
        if (j == numWords) {
            strcpy(words[numWords].word, token);
            words[numWords].count = 1;
            numWords++;
        }

        // Get next word
        token = strtok(NULL, ",.!?;:");
    }

    // Sort words by frequency
    qsort(words, numWords, sizeof(WordCount), compareWords);

    // Print results
    printf("Spell check results:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}