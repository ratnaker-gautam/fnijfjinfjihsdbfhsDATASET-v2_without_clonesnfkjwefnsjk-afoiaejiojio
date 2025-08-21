//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <alloca.h>

#define TABLE_SIZE 101

typedef struct Word {
    char *word;
    size_t count;
} Word;

typedef struct HashNode {
    Word data;
    struct HashNode *next;
} HashNode;

HashNode *table[TABLE_SIZE] = {NULL};

size_t hash(const char *str, size_t size) {
    size_t hash = 0, i;

    for (i = 0; i < strlen(str); i++) {
        hash = (hash * 31 + str[i]) % size;
    }

    return hash;
}

void insert_word(const char *word) {
    size_t index = hash(word, TABLE_SIZE);
    HashNode *new_node = alloca(sizeof(HashNode));

    new_node->data.word = strdup(word);
    new_node->data.count = 1;
    new_node->next = table[index];

    table[index] = new_node;
}

bool search_word(const char *word) {
    size_t index = hash(word, TABLE_SIZE);
    HashNode *current = table[index];

    while (current != NULL) {
        if (strcmp(current->data.word, word) == 0) {
            current->data.count++;
            return true;
        }
        current = current->next;
    }

    insert_word(word);
    return false;
}

int main(int argc, char *argv[]) {
    FILE *file;
    char buffer[1024];
    char *token;
    size_t length;

    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    while (fgets(buffer, sizeof(buffer), file)) {
        token = strtok(buffer, " \t\n\r.,;:!?");

        while (token != NULL) {
            length = strlen(token);

            if (isalpha(token[0])) {
                for (size_t i = 0; i < length; i++) {
                    token[i] = tolower(token[i]);
                }
                search_word(token);
            }

            token = strtok(NULL, " \t\n\r.,;:!?");
        }
    }

    fclose(file);

    printf("\nWord count:\n");

    for (size_t i = 0; i < TABLE_SIZE; i++) {
        if (table[i] != NULL) {
            printf("%s: %ld\n", table[i]->data.word, table[i]->data.count);
        }
    }

    return 0;
}