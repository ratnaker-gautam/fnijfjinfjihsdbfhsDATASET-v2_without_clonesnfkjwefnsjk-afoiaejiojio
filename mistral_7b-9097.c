//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_SIZE 50

typedef struct {
    char word[WORD_SIZE];
    int count;
} Word;

void toLowerCase(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = tolower(str[i]);
    }
}

int main() {
    FILE *file;
    Word words[MAX_WORDS];
    int numWords = 0;
    char line[1024];
    char *token;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Unable to open file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        toLowerCase(line);
        token = strtok(line, " ,.\t\r\n");
        while (token != NULL) {
            int found = 0;
            for (int i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                if (numWords < MAX_WORDS) {
                    strcpy(words[numWords].word, token);
                    words[numWords].count = 1;
                    numWords++;
                } else {
                    printf("Error: Maximum number of words reached.\n");
                    return 1;
                }
            }
            token = strtok(NULL, " ,.\t\r\n");
        }
    }

    fclose(file);

    printf("Word frequencies:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}