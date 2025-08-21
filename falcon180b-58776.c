//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: scalable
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
    const WordCount *w1 = a;
    const WordCount *w2 = b;
    return strcmp(w1->word, w2->word);
}

int main() {
    char input[MAX_WORD_LENGTH];
    char *word;
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;
    int i;

    printf("Enter a string: ");
    fgets(input, MAX_WORD_LENGTH, stdin);

    // Tokenize input string
    word = strtok(input, ",.?!;:");
    while (word!= NULL) {
        if (numWords >= MAX_WORDS) {
            printf("Too many words.\n");
            return 1;
        }
        strcpy(wordCounts[numWords].word, word);
        wordCounts[numWords].count = 1;
        numWords++;
        word = strtok(NULL, ",.?!;:");
    }

    // Sort words alphabetically
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    // Print word count
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}