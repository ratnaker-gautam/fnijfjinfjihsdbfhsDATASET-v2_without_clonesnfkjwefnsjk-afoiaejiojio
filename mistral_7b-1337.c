//MISTRAL-7B DATASET v1.0 Category: Data mining ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define TABLE_SIZE 1000

typedef struct Word {
    char *word;
    int count;
} Word;

typedef struct HashNode {
    Word data;
    struct HashNode *next;
} HashNode;

HashNode *hash_table[TABLE_SIZE];

int hash_func(const char *str) {
    int hash = 0, i;
    for (i = 0; str[i] != '\0'; i++)
        hash = (hash * 31 + str[i]) & (TABLE_SIZE - 1);
    return hash;
}

void insert_word(const char *word) {
    int index = hash_func(word);
    Word *new_word = (Word *)malloc(sizeof(Word));
    new_word->word = strdup(word);
    new_word->count = 1;

    if (hash_table[index] == NULL) {
        hash_table[index] = (HashNode *)malloc(sizeof(HashNode));
        hash_table[index]->data = *new_word;
        hash_table[index]->next = NULL;
    } else {
        HashNode *current = hash_table[index];
        while (current->next != NULL)
            current = current->next;

        current->next = (HashNode *)malloc(sizeof(HashNode));
        current->next->data = *new_word;
        current->next->next = NULL;
    }
}

int main() {
    FILE *file;
    char line[1024], word[256];
    int i;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, " ");
        while (token != NULL) {
            for (i = 0; token[i] != '\0'; i++)
                token[i] = tolower(token[i]);

            insert_word(token);
            token = strtok(NULL, " ");
        }
    }

    fclose(file);

    printf("Word count:\n");
    for (i = 0; i < TABLE_SIZE; i++) {
        if (hash_table[i] != NULL) {
            printf("%s: %d\n", hash_table[i]->data.word, hash_table[i]->data.count);
            free(hash_table[i]->data.word);
            HashNode *temp = hash_table[i];
            hash_table[i] = hash_table[i]->next;
            free(temp);
        }
    }

    return 0;
}