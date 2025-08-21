//Falcon-180B DATASET v1.0 Category: Text processing ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void processText(char *text) {
    char *word = strtok(text, ",.?!;:");
    WordCount words[MAX_WORDS] = {{0}};
    int numWords = 0;

    while (word!= NULL) {
        if (numWords >= MAX_WORDS) {
            printf("Warning: Maximum number of words reached.\n");
            break;
        }

        int i;
        for (i = 0; i < numWords; i++) {
            if (strcmp(word, words[i].word) == 0) {
                words[i].count++;
                break;
            }
        }

        if (i == numWords) {
            strcpy(words[numWords].word, word);
            words[numWords].count = 1;
            numWords++;
        }

        word = strtok(NULL, ",.?!;:");
    }

    qsort(words, numWords, sizeof(WordCount), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    char text[100000];

    printf("Enter some text:\n");
    fgets(text, sizeof(text), stdin);

    processText(text);

    return 0;
}