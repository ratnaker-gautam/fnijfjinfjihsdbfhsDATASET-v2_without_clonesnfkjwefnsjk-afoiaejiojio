//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define TABLE_SIZE 10000

typedef struct HashNode {
    char word[50];
    int freq;
    struct HashNode *next;
} HashNode;

HashNode *table[TABLE_SIZE];

void hash_func(char *str, int *index) {
    int hash = 0;
    for (int i = 0; i < strlen(str); i++) {
        hash += tolower(str[i]) * (i + 1);
    }
    *index = hash % TABLE_SIZE;
}

void add_word(char *word) {
    int index;
    hash_func(word, &index);

    if (table[index] == NULL) {
        HashNode *new_node = (HashNode *) malloc(sizeof(HashNode));
        strcpy(new_node->word, word);
        new_node->freq = 1;
        new_node->next = NULL;
        table[index] = new_node;
    } else {
        HashNode *current = table[index];
        while (current != NULL) {
            if (strcmp(current->word, word) == 0) {
                current->freq++;
                return;
            }
            current = current->next;
        }
        HashNode *new_node = (HashNode *) malloc(sizeof(HashNode));
        strcpy(new_node->word, word);
        new_node->freq = 1;
        new_node->next = current;
        table[index] = new_node;
    }
}

int main() {
    FILE *file = fopen("input.txt", "r");
    char line[1000];
    char *token;

    if (file == NULL) {
        printf("Unable to open file\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        token = strtok(line, " ,.\t\n\r\f\v");
        while (token != NULL) {
            add_word(token);
            token = strtok(NULL, " ,.\t\n\r\f\v");
        }
    }

    fclose(file);

    for (int i = 0; i < TABLE_SIZE; i++) {
        if (table[i] != NULL) {
            printf("Word: %s, Frequency: %d\n", table[i]->word, table[i]->freq);
        }
    }

    return 0;
}