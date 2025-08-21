//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

void readWords(FILE *file, Word words[]) {
    char line[100];
    int i = 0;
    while (fgets(line, sizeof(line), file)!= NULL) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            if (strlen(word) <= MAX_WORD_LENGTH) {
                strcpy(words[i].word, word);
                words[i].count = 1;
                i++;
            }
            word = strtok(NULL, ",.?!;:");
        }
    }
}

void translateWords(Word words[], int numWords) {
    int i, j;
    for (i = 0; i < numWords; i++) {
        for (j = i + 1; j < numWords; j++) {
            if (strcmp(words[i].word, words[j].word) == 0) {
                words[i].count += words[j].count;
                words[j].count = 0;
            }
        }
    }
}

void printWords(Word words[], int numWords) {
    int i;
    for (i = 0; i < numWords; i++) {
        if (words[i].count > 0) {
            printf("%s %d\n", words[i].word, words[i].count);
        }
    }
}

int main() {
    FILE *file;
    Word words[MAX_WORDS];
    int numWords = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    readWords(file, words);
    fclose(file);

    translateWords(words, numWords);

    printWords(words, numWords);

    return 0;
}