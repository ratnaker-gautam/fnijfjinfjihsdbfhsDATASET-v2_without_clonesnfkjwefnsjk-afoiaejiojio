//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    WordCount* wordA = (WordCount*)a;
    WordCount* wordB = (WordCount*)b;
    return strcmp(wordA->word, wordB->word);
}

int main() {
    char inputLine[1000];
    char* word;
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;
    int i;

    printf("Enter text:\n");
    fgets(inputLine, sizeof(inputLine), stdin);

    // Remove newline character
    inputLine[strcspn(inputLine, "\n")] = '\0';

    // Convert to lowercase
    for (i = 0; inputLine[i]; i++) {
        inputLine[i] = tolower(inputLine[i]);
    }

    // Tokenize input
    word = strtok(inputLine, ",.?!;:");
    while (word!= NULL) {
        if (numWords >= MAX_WORDS) {
            printf("Error: Too many words.\n");
            exit(1);
        }
        strcpy(wordCounts[numWords].word, word);
        wordCounts[numWords].count = 1;
        numWords++;
        word = strtok(NULL, ",.?!;:");
    }

    // Sort words alphabetically
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    // Print word counts
    printf("Word counts:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}