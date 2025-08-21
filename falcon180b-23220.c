//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void initWords(WordCount words[]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        strcpy(words[i].word, "");
        words[i].count = 0;
    }
}

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *) a;
    WordCount *wordB = (WordCount *) b;
    return strcmp(wordA->word, wordB->word);
}

void countWords(char *text, WordCount words[]) {
    char *word = strtok(text, ",.?!;:");
    while (word!= NULL) {
        int len = strlen(word);
        if (len > 0 && len <= MAX_WORD_LEN) {
            for (int i = 0; i < MAX_WORDS; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    break;
                }
            }
        }
        word = strtok(NULL, ",.?!;:");
    }
}

void printWords(WordCount words[]) {
    qsort(words, MAX_WORDS, sizeof(WordCount), compareWords);
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].word, "")!= 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main() {
    char text[100000];
    WordCount words[MAX_WORDS];

    initWords(words);

    printf("Enter text:\n");
    fgets(text, sizeof(text), stdin);

    countWords(text, words);

    printf("Word count:\n");
    printWords(words);

    return 0;
}