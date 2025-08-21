//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define WORD_SIZE 50

typedef struct Word {
    char str[WORD_SIZE];
    int count;
} Word;

void countWords(char *line, Word *words, int *numWords) {
    int currentWordIndex = 0;
    int inWord = 0;
    int i;

    for (i = 0; line[i] != '\0'; i++) {
        if (isspace(line[i])) {
            if (inWord) {
                words[currentWordIndex].count++;
                inWord = 0;
            }
            if (i > 0 && !isspace(line[i-1])) {
                currentWordIndex++;
                if (currentWordIndex >= WORD_SIZE) {
                    printf("Error: Too many words.\n");
                    exit(1);
                }
            }
        } else {
            if (!inWord) {
                strncpy(words[currentWordIndex].str, &line[i], WORD_SIZE-1);
                words[currentWordIndex].count = 1;
                inWord = 1;
            }
        }
    }

    if (inWord) {
        words[currentWordIndex].count++;
        *numWords = currentWordIndex + 1;
    } else {
        *numWords = currentWordIndex;
    }
}

int main(int argc, char *argv[]) {
    char line[1024];
    Word words[1024];
    int numWords;

    if (argc != 2) {
        printf("Usage: %s <file>\n", argv[0]);
        exit(1);
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("Error opening file.");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        countWords(line, words, &numWords);
        int i;
        for (i = 0; i < numWords; i++) {
            printf("%s: %d\n", words[i].str, words[i].count);
        }
    }

    fclose(fp);
    return 0;
}