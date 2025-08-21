//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TABLE_SIZE 10000
#define WORD_LENGTH 50

typedef struct Word {
    char word[WORD_LENGTH];
    int count;
} Word;

int hash(char *word) {
    int hash = 0;
    for (int i = 0; i < strlen(word); i++) {
        hash += tolower((unsigned char)word[i]);
    }
    return hash % TABLE_SIZE;
}

void insertOrIncrement(Word **table, char *word) {
    int index = hash(word);
    Word *current = table[index];

    if (current == NULL) {
        current = (Word *)malloc(sizeof(Word));
        strcpy(current->word, word);
        current->count = 1;
        table[index] = current;
    } else {
        current->count++;
    }
}

int main() {
    FILE *file = fopen("input.txt", "r");
    Word *table[TABLE_SIZE] = {NULL};

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char line[1024];
    char *token;

    while (fgets(line, sizeof(line), file)) {
        token = strtok(line, " \t\n\r.,;:!?");
        while (token != NULL) {
            insertOrIncrement(table, token);
            token = strtok(NULL, " \t\n\r.,;:!?");
        }
    }

    fclose(file);

    printf("\nWord frequencies:\n");
    for (int i = 0; i < TABLE_SIZE; i++) {
        if (table[i] != NULL) {
            printf("%s: %d\n", table[i]->word, table[i]->count);
            free(table[i]);
        }
    }

    return 0;
}