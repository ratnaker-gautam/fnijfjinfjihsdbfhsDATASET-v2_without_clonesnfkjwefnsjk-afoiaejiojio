//Falcon-180B DATASET v1.0 Category: Text processing ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    const WordCount* wordA = (const WordCount*)a;
    const WordCount* wordB = (const WordCount*)b;

    return strcmp(wordA->word, wordB->word);
}

void processWords(char* text) {
    int wordCount = 0;
    WordCount words[MAX_WORDS];

    char* word = strtok(text, ",.?!;:\"'()[]{}<>");
    while (word!= NULL) {
        if (wordCount >= MAX_WORDS) {
            printf("Too many words. Exiting.\n");
            exit(1);
        }

        int wordLength = strlen(word);
        if (wordLength >= MAX_WORD_LENGTH) {
            printf("Word is too long. Skipping.\n");
            continue;
        }

        strcpy(words[wordCount].word, word);
        words[wordCount].count = 1;
        wordCount++;

        word = strtok(NULL, ",.?!;:\"'()[]{}<>");
    }

    qsort(words, wordCount, sizeof(WordCount), compareWords);

    printf("Word count:\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    char text[100000];

    printf("Enter text: ");
    fgets(text, sizeof(text), stdin);

    processWords(text);

    return 0;
}