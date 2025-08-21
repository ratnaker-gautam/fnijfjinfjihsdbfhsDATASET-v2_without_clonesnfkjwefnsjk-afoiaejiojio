//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    const WordCount *wc1 = a;
    const WordCount *wc2 = b;
    return strcmp(wc1->word, wc2->word);
}

void printWords(WordCount *wordCounts, int numWords) {
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    char text[1000000];
    char word[MAX_WORD_LEN];
    char *token;
    int numWords = 0;
    WordCount wordCounts[MAX_WORDS];

    printf("Enter thy text to be spelle-checked: ");
    fgets(text, sizeof(text), stdin);

    token = strtok(text, ",.?!;:");
    while (token!= NULL) {
        if (numWords >= MAX_WORDS) {
            printf("Thou hast exceeded the limit of words!\n");
            return 1;
        }
        strcpy(wordCounts[numWords].word, token);
        numWords++;
        token = strtok(NULL, ",.?!;:");
    }

    for (int i = 0; i < numWords; i++) {
        if (isalpha(wordCounts[i].word[0])) {
            wordCounts[i].count++;
        } else {
            printf("'%s' is not a word!\n", wordCounts[i].word);
        }
    }

    printWords(wordCounts, numWords);

    return 0;
}