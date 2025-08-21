//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 100000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    const WordCount* wordA = (const WordCount*)a;
    const WordCount* wordB = (const WordCount*)b;
    return strcmp(wordA->word, wordB->word);
}

int main() {
    char input[100000];
    char* word;
    WordCount words[MAX_NUM_WORDS];
    int numWords = 0;
    int i;

    printf("Enter a string:\n");
    fgets(input, sizeof(input), stdin);

    // Remove newline character from input
    input[strcspn(input, "\n")] = '\0';

    // Tokenize input string
    word = strtok(input, ",.!?;:");
    while (word!= NULL) {
        if (numWords >= MAX_NUM_WORDS) {
            printf("Error: Too many words.\n");
            exit(1);
        }
        // Convert word to lowercase
        for (i = 0; i < strlen(word); i++) {
            word[i] = tolower(word[i]);
        }
        // Check if word is already in array
        int j;
        for (j = 0; j < numWords; j++) {
            if (strcmp(word, words[j].word) == 0) {
                words[j].count++;
                break;
            }
        }
        // Add new word to array
        if (j == numWords) {
            strncpy(words[numWords].word, word, MAX_WORD_LENGTH);
            words[numWords].count = 1;
            numWords++;
        }
        word = strtok(NULL, ",.!?;:");
    }

    // Sort array by word count
    qsort(words, numWords, sizeof(WordCount), compareWords);

    // Print word count
    printf("Word count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}