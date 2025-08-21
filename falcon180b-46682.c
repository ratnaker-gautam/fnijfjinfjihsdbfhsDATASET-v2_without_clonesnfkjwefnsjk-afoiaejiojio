//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int compareWords(const void *a, const void *b) {
    Word *wordA = (Word *)a;
    Word *wordB = (Word *)b;
    return strcmp(wordA->word, wordB->word);
}

void printWords(Word *words, int numWords) {
    qsort(words, numWords, sizeof(Word), compareWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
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
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *word = strtok(line, " \t\n\r\f\v.,?!;:");
        while (word!= NULL) {
            int len = strlen(word);
            if (len > MAX_WORD_LENGTH) {
                len = MAX_WORD_LENGTH;
            }
            strncpy(words[numWords].word, word, len);
            words[numWords].count = 1;
            numWords++;
            word = strtok(NULL, " \t\n\r\f\v.,?!;:");
        }
    }

    fclose(file);

    printWords(words, numWords);

    return 0;
}