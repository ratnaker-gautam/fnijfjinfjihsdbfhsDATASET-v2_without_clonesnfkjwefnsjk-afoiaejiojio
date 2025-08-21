//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

int compareWords(const void *a, const void *b) {
    const Word *wordA = a;
    const Word *wordB = b;

    if (wordA->length > wordB->length) {
        return -1;
    } else if (wordA->length < wordB->length) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    Word words[MAX_WORDS];
    int numWords = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        int length = strlen(line);
        if (length > 0 && line[length - 1] == '\n') {
            line[--length] = '\0';
        }

        if (numWords >= MAX_WORDS) {
            printf("Too many words.\n");
            break;
        }

        words[numWords].length = length;
        strcpy(words[numWords].word, line);
        ++numWords;
    }

    fclose(file);

    qsort(words, numWords, sizeof(Word), compareWords);

    for (int i = 0; i < numWords; ++i) {
        printf("%s\n", words[i].word);
    }

    return 0;
}