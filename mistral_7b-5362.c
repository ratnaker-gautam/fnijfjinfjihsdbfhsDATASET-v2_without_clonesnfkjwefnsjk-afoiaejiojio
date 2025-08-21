//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LEN 50

typedef struct {
    char word[WORD_LEN];
    int count;
} Word;

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int isSeparator(char c) {
    return (c == ' ' || c == '\n' || c == '\t');
}

int main(int argc, char *argv[]) {
    Word words[MAX_WORDS];

    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (!fp) {
        perror("Error opening file");
        return 1;
    }

    int numWords = 0;
    char word[WORD_LEN];

    while (fscanf(fp, "%s%*c", word) == 1) {
        toLowerCase(word);
        int i;
        for (i = 0; i < numWords; i++) {
            if (strcmp(words[i].word, word) == 0) {
                words[i].count++;
                break;
            }
        }

        if (i == numWords) {
            if (numWords == MAX_WORDS) {
                printf("Too many unique words. Increase MAX_WORDS.\n");
                fclose(fp);
                return 1;
            }
            strcpy(words[numWords++].word, word);
            words[numWords - 1].count = 1;
        }
    }

    fclose(fp);

    printf("Word frequencies:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}