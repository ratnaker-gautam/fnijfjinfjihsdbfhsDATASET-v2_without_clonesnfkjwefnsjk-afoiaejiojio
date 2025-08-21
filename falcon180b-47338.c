//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 50
#define MAX_NUM_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH+1];
    int count;
} WordFrequency;

bool isValidWord(char* word) {
    int i = 0;
    while (word[i]!= '\0') {
        if (!isalpha(word[i])) {
            return false;
        }
        i++;
    }
    return true;
}

int compareWords(const void* a, const void* b) {
    const WordFrequency* w1 = (const WordFrequency*)a;
    const WordFrequency* w2 = (const WordFrequency*)b;
    return strcmp(w1->word, w2->word);
}

int main() {
    char input[1000];
    int numWords = 0;
    WordFrequency words[MAX_NUM_WORDS];

    printf("Enter thy text to analyze, noble lord/lady:\n");
    fgets(input, sizeof(input), stdin);

    char* word = strtok(input, ",.?!;:");
    while (word!= NULL && numWords < MAX_NUM_WORDS) {
        if (isValidWord(word)) {
            int i = 0;
            while (i < numWords && strcmp(words[i].word, word)!= 0) {
                i++;
            }
            if (i == numWords) {
                strcpy(words[numWords].word, word);
                words[numWords].count = 1;
                numWords++;
            } else {
                words[i].count++;
            }
        }
        word = strtok(NULL, ",.?!;:");
    }

    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    printf("Word\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}