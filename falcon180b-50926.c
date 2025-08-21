//Falcon-180B DATASET v1.0 Category: Educational ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int compare(const void *a, const void *b) {
    const Word *wordA = a;
    const Word *wordB = b;

    if (wordA->count > wordB->count) {
        return -1;
    } else if (wordA->count < wordB->count) {
        return 1;
    } else {
        return 0;
    }
}

void readWords(FILE *file, Word *words) {
    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%s", word)!= EOF) {
        int wordIndex = 0;
        while (wordIndex < MAX_WORDS && words[wordIndex].word[0]!= '\0') {
            if (strcmp(word, words[wordIndex].word) == 0) {
                words[wordIndex].count++;
                break;
            }
            wordIndex++;
        }
        if (wordIndex == MAX_WORDS) {
            printf("Max number of words reached.\n");
        } else if (word[0]!= '\0') {
            strcpy(words[wordIndex].word, word);
            words[wordIndex].count = 1;
        }
    }
}

void printWords(Word *words) {
    qsort(words, MAX_WORDS, sizeof(Word), compare);
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].word[0]!= '\0') {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main() {
    Word words[MAX_WORDS];
    for (int i = 0; i < MAX_WORDS; i++) {
        strcpy(words[i].word, "");
        words[i].count = 0;
    }

    FILE *file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    readWords(file, words);
    fclose(file);

    printWords(words);

    return 0;
}