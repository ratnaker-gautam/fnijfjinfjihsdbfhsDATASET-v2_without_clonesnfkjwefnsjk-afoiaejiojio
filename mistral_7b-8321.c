//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: high level of detail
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

void toLower(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = tolower(str[i]);
    }
}

int isDelimiter(char c) {
    return (c == ' ' || c == '\n' || c == '\t');
}

int isAlpha(char c) {
    return (isalpha(c) || isdigit(c) || c == '_');
}

void addWord(Word *words, char *word, int *numWords) {
    for (int i = 0; i < *numWords; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }

    if (*numWords == MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        exit(EXIT_FAILURE);
    }

    strcpy(words[*numWords].word, word);
    words[*numWords].count = 1;
    (*numWords)++;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    Word words[MAX_WORDS];
    int numWords = 0;
    char line[1024];
    char word[WORD_LENGTH];

    while (fgets(line, sizeof(line), file) != NULL) {
        toLower(line);
        char *token = strtok(line, " \n\t");
        while (token != NULL) {
            int len = strlen(token);
            if (len > 0 && len < WORD_LENGTH) {
                for (int i = 0; i < len; i++) {
                    if (!isAlpha(token[i])) {
                        token[i] = '\0';
                        break;
                    }
                }
                addWord(words, token, &numWords);
            }
            token = strtok(NULL, " \n\t");
        }
    }

    fclose(file);

    printf("Word count:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return EXIT_SUCCESS;
}