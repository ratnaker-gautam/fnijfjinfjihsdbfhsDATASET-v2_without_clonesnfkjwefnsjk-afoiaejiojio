//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TABLE_SIZE 101

typedef struct HashNode {
    char *word;
    int count;
    struct HashNode *next;
} HashNode;

HashNode *table[TABLE_SIZE];

int hash(char *str) {
    int hash = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        hash += tolower(str[i]);
    }
    return hash % TABLE_SIZE;
}

void add_word(char *word) {
    int index = hash(word);
    if (table[index] == NULL) {
        table[index] = (HashNode *) malloc(sizeof(HashNode));
        table[index]->word = (char *) malloc((strlen(word) + 1) * sizeof(char));
        strcpy(table[index]->word, word);
        table[index]->count = 1;
        table[index]->next = NULL;
    } else {
        HashNode *current = table[index];
        while (current != NULL) {
            if (strcmp(current->word, word) == 0) {
                current->count++;
                return;
            }
            current = current->next;
        }
        HashNode *new_node = (HashNode *) malloc(sizeof(HashNode));
        new_node->word = (char *) malloc((strlen(word) + 1) * sizeof(char));
        strcpy(new_node->word, word);
        new_node->count = 1;
        new_node->next = NULL;
        current->next = new_node;
    }
}

int main() {
    char text[1000];
    printf("Enter text: ");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = '\0';

    char *token = strtok(text, " ");
    while (token != NULL) {
        add_word(token);
        token = strtok(NULL, " ");
    }

    printf("\nWord frequencies:\n");
    for (int i = 0; i < TABLE_SIZE; i++) {
        if (table[i] != NULL) {
            printf("Index %d:\n", i);
            HashNode *current = table[i];
            while (current != NULL) {
                printf("\t%s: %d\n", current->word, current->count);
                current = current->next;
            }
        }
    }

    return 0;
}