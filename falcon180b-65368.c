//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    const WordCount* wc1 = a;
    const WordCount* wc2 = b;
    return strcmp(wc1->word, wc2->word);
}

int main() {
    FILE* file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    char line[1000];
    char* word = strtok(line, ",.?!;:");
    WordCount words[MAX_WORDS];
    int numWords = 0;

    while (word!= NULL) {
        if (numWords >= MAX_WORDS) {
            printf("Error: Too many words.\n");
            fclose(file);
            return 1;
        }

        int wordLength = strlen(word);
        if (wordLength > MAX_WORD_LENGTH) {
            printf("Error: Word too long.\n");
            fclose(file);
            return 1;
        }

        WordCount wc;
        strcpy(wc.word, word);
        wc.count = 1;

        int i;
        for (i = 0; i < numWords; i++) {
            if (strcmp(words[i].word, word) == 0) {
                words[i].count++;
                break;
            }
        }

        if (i == numWords) {
            memcpy(&words[numWords], &wc, sizeof(WordCount));
            numWords++;
        }

        word = strtok(NULL, ",.?!;:");
    }

    fclose(file);

    qsort(words, numWords, sizeof(WordCount), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}