//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_SIZE 50

typedef struct Word {
    char word[WORD_SIZE];
    int count;
} Word;

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int isDelimiter(char c) {
    return (c == ' ' || c == '\n' || c == '\t');
}

void addWord(Word *words, int *numWords, char *str) {
    for (int i = 0; i < *numWords; i++) {
        if (strcmp(words[i].word, str) == 0) {
            words[i].count++;
            return;
        }
    }

    if (*numWords == MAX_WORDS) {
        Word *newWords = (Word *)realloc(words, sizeof(Word) * (MAX_WORDS + 100));
        if (newWords == NULL) {
            printf("Memory allocation failed!\n");
            exit(EXIT_FAILURE);
        }
        words = newWords;
    }

    strcpy(words[*numWords].word, str);
    words[*numWords].count = 1;
    *numWords += 1;
}

int main() {
    FILE *file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file!\n");
        return EXIT_FAILURE;
    }

    Word words[MAX_WORDS];
    int numWords = 0;
    char line[1024];

    while (fgets(line, sizeof(line), file) != NULL) {
        toLowerCase(line);
        char *token = strtok(line, " .,\n\t");
        while (token != NULL) {
            addWord(words, &numWords, token);
            token = strtok(NULL, " .,\n\t");
        }
    }

    fclose(file);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return EXIT_SUCCESS;
}