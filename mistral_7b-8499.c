//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: calm
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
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
    Word words[MAX_WORDS];
    int numWords = 0;
    char line[1024];

    FILE *fp = fopen("input.txt", "r");

    if (!fp) {
        fprintf(stderr, "Could not open file\n");
        return 1;
    }

    while (fgets(line, sizeof(line), fp)) {
        toLowerCase(line);
        char *token = strtok(line, " .,\n");
        while (token) {
            int found = 0;
            for (int i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                if (numWords >= MAX_WORDS) {
                    fprintf(stderr, "Maximum number of words reached\n");
                    break;
                }
                strcpy(words[numWords].word, token);
                words[numWords].count = 1;
                numWords++;
            }
            token = strtok(NULL, " .,\n");
        }
    }

    fclose(fp);

    printf("Word frequencies:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}