//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 1024
#define WORD_SIZE 64
#define TABLE_SIZE 256

typedef struct Word {
    char *word;
    int count;
} Word;

void toLowerCase(char *str) {
    for (int i = 0; str[i] != '\0'; ++i) {
        if (isupper((unsigned char)str[i])) {
            str[i] += 32;
        }
    }
}

int hashFunction(char *str) {
    int hash = 5381;
    int c;

    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */
    }

    return hash % TABLE_SIZE;
}

void insertWord(Word **table, char *word) {
    int index = hashFunction(word);

    if (table[index] == NULL) {
        table[index] = (Word *) malloc(sizeof(Word));
        table[index]->word = (char *) malloc((strlen(word) + 1) * sizeof(char));
        strcpy(table[index]->word, word);
        table[index]->count = 1;
    } else {
        while (table[index] != NULL && strcmp(table[index]->word, word) != 0) {
            index = (index + 1) % TABLE_SIZE;
        }

        if (table[index] == NULL) {
            table[index] = (Word *) malloc(sizeof(Word));
            table[index]->word = (char *) malloc((strlen(word) + 1) * sizeof(char));
            strcpy(table[index]->word, word);
            table[index]->count = 1;
        } else {
            table[index]->count++;
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    Word *table[TABLE_SIZE] = {NULL};

    char buffer[BUFFER_SIZE];
    int position = 0;

    while (fgets(buffer, BUFFER_SIZE, file) != NULL) {
        toLowerCase(buffer);
        char *token = strtok(buffer, " ");

        while (token != NULL) {
            insertWord(table, token);
            token = strtok(NULL, " ");
        }
    }

    fclose(file);

    printf("Word Frequency Table:\n");

    for (int i = 0; i < TABLE_SIZE; ++i) {
        if (table[i] != NULL) {
            printf("%s: %d\n", table[i]->word, table[i]->count);
            free(table[i]->word);
            free(table[i]);
        }
    }

    return 0;
}