//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: sophisticated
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

int hashFunc(char *str) {
    int hash = 0;
    for (int i = 0; str[i]; i++) {
        hash += tolower(str[i]);
    }
    return hash % TABLE_SIZE;
}

bool isWord(char *str) {
    for (int i = 0; str[i]; i++) {
        if (!isalpha(str[i]) && str[i] != '\'' && str[i] != '\'' && str[i] != ' ') {
            return false;
        }
    }
    return true;
}

Word *createWord(char *str) {
    Word *newWord = (Word *) malloc(sizeof(Word));
    newWord->word = strdup(str);
    newWord->count = 1;
    return newWord;
}

void insertWord(Word **table, char *word) {
    int index = hashFunc(word);
    if (!table[index]) {
        table[index] = createWord(word);
    } else {
        table[index]->count++;
    }
}

void displayTable(Word **table) {
    printf("Word\tFrequency\n");
    for (int i = 0; i < TABLE_SIZE; i++) {
        if (table[i]) {
            printf("%s\t%d\n", table[i]->word, table[i]->count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    Word *table[TABLE_SIZE] = {0};

    char buffer[1024] = {0};
    while (fgets(buffer, sizeof(buffer), file)) {
        char *token = strtok(buffer, " \n");
        while (token) {
            toLowerCase(token);
            if (isWord(token)) {
                insertWord(table, token);
            }
            token = strtok(NULL, " \n");
        }
    }

    fclose(file);

    displayTable(table);

    for (int i = 0; i < TABLE_SIZE; i++) {
        if (table[i]) {
            free(table[i]->word);
            free(table[i]);
        }
    }

    return 0;
}