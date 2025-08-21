//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TABLE_SIZE 10000

typedef struct Word {
    char *word;
    int count;
} Word;

int hash(char *str) {
    int hash = 5381;
    int c;

    while ((c = *str++))
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */

    return hash % TABLE_SIZE;
}

void addWord(Word **table, char *word) {
    int index = hash(word);

    if (!table[index]) {
        table[index] = malloc(sizeof(Word));
        strcpy(table[index]->word, word);
        table[index]->count = 1;
    } else {
        table[index]->count++;
    }
}

void processLine(Word **table, char *line) {
    char *token;
    char word[50];

    token = strtok(line, " ,.-");

    while (token != NULL) {
        strcpy(word, token);

        for (int i = 0; i < strlen(word); i++) {
            word[i] = tolower(word[i]);
        }

        addWord(table, word);
        token = strtok(NULL, " ,.-");
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    Word *table[TABLE_SIZE];

    if (argc != 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char line[200];

    while (fgets(line, sizeof(line), file)) {
        processLine(table, line);
    }

    fclose(file);

    printf("\nWord count:\n");

    for (int i = 0; i < TABLE_SIZE; i++) {
        if (table[i]) {
            printf("%s: %d\n", table[i]->word, table[i]->count);
            free(table[i]->word);
            free(table[i]);
        }
    }

    return 0;
}