//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define TABLE_SIZE 10000

typedef struct HashNode {
    char *word;
    int count;
    struct HashNode *next;
} HashNode;

unsigned long hash(char *str) {
    unsigned long hash = 5381;
    int c;

    while ((c = *str++))
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */

    return hash % TABLE_SIZE;
}

HashNode* create_node(char *word) {
    HashNode *new_node = (HashNode*)malloc(sizeof(HashNode));
    new_node->word = strdup(word);
    new_node->count = 1;
    new_node->next = NULL;
    return new_node;
}

void insert_word(HashNode **hash_table, char *word) {
    unsigned long index = hash(word);

    if (hash_table[index] == NULL) {
        hash_table[index] = create_node(word);
    } else {
        HashNode *current = hash_table[index];

        while (current != NULL) {
            if (strcmp(current->word, word) == 0) {
                current->count++;
                free(word);
                return;
            }
            current = current->next;
        }

        hash_table[index] = create_node(word);
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    char buffer[256];
    char *token;
    HashNode *hash_table[TABLE_SIZE] = {NULL};

    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        perror("Error opening file.");
        return 1;
    }

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        token = strtok(buffer, " \t\n.,;:!");

        while (token != NULL) {
            for (int i = 0; token[i] != '\0'; i++) {
                token[i] = tolower(token[i]);
            }
            insert_word(hash_table, token);
            token = strtok(NULL, " \t\n.,;:!");
        }
    }

    fclose(file);

    for (int i = 0; i < TABLE_SIZE; i++) {
        if (hash_table[i] != NULL) {
            printf("Word: %s, Count: %d\n", hash_table[i]->word, hash_table[i]->count);
            free(hash_table[i]->word);
            HashNode *temp = hash_table[i];
            hash_table[i] = hash_table[i]->next;
            free(temp);
        }
    }

    return 0;
}