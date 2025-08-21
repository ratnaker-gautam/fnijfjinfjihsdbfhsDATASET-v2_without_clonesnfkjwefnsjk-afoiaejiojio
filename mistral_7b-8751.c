//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50

typedef struct Word {
    char word[WORD_LENGTH];
    int count;
} Word;

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        if (isalpha(str[i])) {
            str[i] = tolower(str[i]);
        }
    }
}

int main() {
    FILE *file;
    Word words[MAX_WORDS];
    int numWords = 0;

    if ((file = fopen("input.txt", "r")) == NULL) {
        printf("Unable to open file.\n");
        return 1;
    }

    char line[1024];
    char *token;

    while (fgets(line, sizeof(line), file) != NULL) {
        toLowerCase(line);
        token = strtok(line, " ,.-:;()\"'!?");

        while (token != NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Too many words.\n");
                fclose(file);
                return 1;
            }

            strcpy(words[numWords].word, token);
            words[numWords].count = 1;
            numWords++;

            token = strtok(NULL, " ,.-:;()\"'!?");
        }
    }

    fclose(file);

    printf("\nWord count:\n");

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}