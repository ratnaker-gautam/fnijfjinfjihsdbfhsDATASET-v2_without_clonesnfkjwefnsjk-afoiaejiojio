//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define TABLE_SIZE 128

typedef struct HashNode {
    char ch;
    int count;
    struct HashNode *next;
} HashNode;

HashNode* createNode(char ch) {
    HashNode* newNode = (HashNode*) malloc(sizeof(HashNode));
    if (!newNode) {
        fprintf(stderr, "Memory error!\n");
        exit(EXIT_FAILURE);
    }
    newNode->ch = ch;
    newNode->count = 0;
    newNode->next = NULL;
    return newNode;
}

unsigned long hash(char key) {
    unsigned long h = 5381;
    h = ((h << 5) + h) + key;
    return h % TABLE_SIZE;
}

void insert(HashNode **table, char ch) {
    unsigned long index = hash(ch);
    HashNode* current = table[index];

    if (current == NULL) {
        table[index] = createNode(ch);
    } else {
        while (current != NULL && current->ch != ch) {
            current = current->next;
        }

        if (current == NULL) {
            current->next = createNode(ch);
        } else {
            current->count++;
        }
    }
}

void printFrequency(HashNode **table) {
    printf("\nCharacter frequencies:\n");
    for (int i = 0; i < TABLE_SIZE; i++) {
        HashNode* node = table[i];

        if (node != NULL) {
            printf("%c : %d\n", node->ch, node->count);

            while (node->next != NULL) {
                node = node->next;
                printf("%c : %d\n", node->ch, node->count);
            }
        }
    }
}

int main() {
    char str[101] = "Coding is fun! I love C programming!";
    int strLength = strlen(str);

    HashNode *hashTable[TABLE_SIZE] = {NULL};

    for (int i = 0; i < strLength; i++) {
        char ch = tolower(str[i]);
        insert(hashTable, ch);
    }

    printFrequency(hashTable);

    return 0;
}