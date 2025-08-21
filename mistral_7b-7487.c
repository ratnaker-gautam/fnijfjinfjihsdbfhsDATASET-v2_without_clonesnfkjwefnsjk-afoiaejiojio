//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TABLE_SIZE 10000

typedef struct Word {
    char *word;
    int count;
    struct Word *next;
} Word;

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

unsigned long hash(char *str) {
    unsigned long hash = 5381;
    int c;

    while ((c = *str++))
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */

    return hash % TABLE_SIZE;
}

Word *createWord(char *word) {
    Word *newWord = (Word *)malloc(sizeof(Word));
    newWord->word = strdup(word);
    newWord->count = 1;
    newWord->next = NULL;
    return newWord;
}

void addWord(Word **table, char *word) {
    unsigned long index = hash(word);

    if (!table[index]) {
        table[index] = createWord(word);
    } else {
        Word *current = table[index];
        while (current != NULL) {
            if (strcmp(current->word, word) == 0) {
                current->count++;
                free(word);
                return;
            }
            current = current->next;
        }

        Word *newWord = createWord(word);
        newWord->next = table[index];
        table[index] = newWord;
    }
}

int main() {
    FILE *file = fopen("input.txt", "r");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    Word *table[TABLE_SIZE];
    for (int i = 0; i < TABLE_SIZE; i++) {
        table[i] = NULL;
    }

    char line[1024];
    char *token;

    while (fgets(line, sizeof(line), file)) {
        toLowerCase(line);
        token = strtok(line, " ");
        while (token != NULL) {
            addWord(table, token);
            token = strtok(NULL, " ");
        }
    }

    fclose(file);

    for (int i = 0; i < TABLE_SIZE; i++) {
        if (table[i]) {
            printf("Index %d:\n", i);
            Word *current = table[i];
            while (current != NULL) {
                printf("%s: %d\n", current->word, current->count);
                current = current->next;
            }
            printf("\n");
        }
    }

    return 0;
}