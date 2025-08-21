//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LEN 50

typedef struct Word {
    char word[WORD_LEN];
    int count;
} Word;

void toLowerCase(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = tolower(str[i]);
    }
}

int isDelimiter(char c) {
    return (c == ' ' || c == '\n' || c == '\t');
}

int main() {
    Word words[MAX_WORDS];
    int numWords = 0;

    char input[1024];
    FILE *file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(input, sizeof(input), file) != NULL) {
        toLowerCase(input);
        char *token = strtok(input, " .,\n\t");
        while (token != NULL) {
            int isWordExists = 0;

            for (int i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    words[i].count++;
                    isWordExists = 1;
                    break;
                }
            }

            if (!isWordExists) {
                if (numWords >= MAX_WORDS) {
                    printf("Maximum number of words reached.\n");
                    break;
                }

                strcpy(words[numWords].word, token);
                words[numWords].count = 1;
                numWords++;
            }

            token = strtok(NULL, " .,\n\t");
        }
    }

    fclose(file);

    printf("Word Frequency Counter:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s : %d\n", words[i].word, words[i].count);
    }

    return 0;
}