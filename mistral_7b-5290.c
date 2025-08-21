//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define TABLE_SIZE 101

typedef struct Word {
    char *word;
    int count;
} Word;

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

bool isDelimiter(char c) {
    return (c == ' ' || c == '\n' || c == '\t');
}

int hashFunction(char *str) {
    int hash = 5381;
    int length = strlen(str);

    for (int i = 0; i < length; i++) {
        hash = ((hash << 5) + hash) + str[i]; /* hash * 31 + c */
    }

    return hash % TABLE_SIZE;
}

Word *createWord(char *word) {
    Word *newWord = (Word *)calloc(1, sizeof(Word));
    newWord->word = strdup(word);
    newWord->count = 1;
    return newWord;
}

void insertWord(Word **table, char *word) {
    int index = hashFunction(word);

    if (!table[index]) {
        table[index] = createWord(word);
    } else {
        table[index]->count++;
    }
}

void readWordsFromFile(char *fileName, Word **table) {
    FILE *file = fopen(fileName, "r");

    if (!file) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char line[1024];
    char *token;

    while (fgets(line, sizeof(line), file)) {
        token = strtok(line, " \t\n");

        while (token) {
            toLowerCase(token);
            insertWord(table, token);
            token = strtok(NULL, " \t\n");
        }
    }

    fclose(file);
}

void printWordCounts(Word **table) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        if (table[i]) {
            printf("%s: %d\n", table[i]->word, table[i]->count);
            free(table[i]->word);
            free(table[i]);
        }
    }
}

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Word *table[TABLE_SIZE];

    readWordsFromFile(argv[1], table);
    printWordCounts(table);

    for (int i = 0; i < TABLE_SIZE; i++) {
        if (table[i]) {
            free(table[i]->word);
            free(table[i]);
        }
    }

    return EXIT_SUCCESS;
}