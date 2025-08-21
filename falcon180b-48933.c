//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordFrequency words[MAX_WORDS];
    int numWords = 0;
    int i, j;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        numWords = 0;
        for (i = 0; i < MAX_WORDS; i++) {
            words[i].count = 0;
        }

        char *token = strtok(line, " ");
        while (token!= NULL) {
            strcpy(word, token);
            for (j = 0; j < numWords; j++) {
                if (strcmp(word, words[j].word) == 0) {
                    words[j].count++;
                    break;
                }
            }
            if (j == numWords) {
                strcpy(words[numWords].word, word);
                numWords++;
            }
            token = strtok(NULL, " ");
        }

        for (i = 0; i < numWords; i++) {
            printf("%s %d\n", words[i].word, words[i].count);
        }
    }

    fclose(file);
    return 0;
}