//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define WORD_LEN 50

typedef struct {
    char word[WORD_LEN];
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    const WordFrequency *w1 = a;
    const WordFrequency *w2 = b;
    return strcmp(w1->word, w2->word);
}

int main() {
    char text[1000000];
    int textLen = 0;
    char word[WORD_LEN];
    int wordLen = 0;
    WordFrequency words[MAX_WORDS];
    int numWords = 0;

    printf("Enter some text: ");
    fgets(text, sizeof(text), stdin);

    textLen = strlen(text);
    for (int i = 0; i < textLen; i++) {
        if (isalpha(text[i])) {
            if (wordLen == WORD_LEN - 1) {
                printf("Error: Word is too long.\n");
                return 1;
            }
            word[wordLen++] = tolower(text[i]);
        } else {
            if (wordLen > 0) {
                word[wordLen] = '\0';
                if (numWords >= MAX_WORDS) {
                    printf("Error: Too many words.\n");
                    return 1;
                }
                strcpy(words[numWords].word, word);
                words[numWords].count = 1;
                numWords++;
                wordLen = 0;
            }
        }
    }

    if (wordLen > 0) {
        word[wordLen] = '\0';
        if (numWords >= MAX_WORDS) {
            printf("Error: Too many words.\n");
            return 1;
        }
        strcpy(words[numWords].word, word);
        words[numWords].count = 1;
        numWords++;
    }

    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    printf("Word frequency count:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}