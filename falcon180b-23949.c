//Falcon-180B DATASET v1.0 Category: Text processing ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordCountA = (WordCount *) a;
    WordCount *wordCountB = (WordCount *) b;

    return strcmp(wordCountA->word, wordCountB->word);
}

void countWords(char *text) {
    char *word = strtok(text, ",.?!;:\"'");
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;

    while (word!= NULL && numWords < MAX_WORDS) {
        int i;
        for (i = 0; i < numWords; i++) {
            if (strcmp(word, wordCounts[i].word) == 0) {
                wordCounts[i].count++;
                break;
            }
        }

        if (i == numWords) {
            strncpy(wordCounts[numWords].word, word, MAX_WORD_LENGTH);
            wordCounts[numWords].count = 1;
            numWords++;
        }

        word = strtok(NULL, ",.?!;:\"'");
    }

    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    char text[1000];

    printf("Enter a block of text: ");
    fgets(text, sizeof(text), stdin);

    countWords(text);

    return 0;
}