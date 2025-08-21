//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct Word {
    char* word;
    int count;
} Word;

typedef struct HashNode {
    Word data;
    struct HashNode* next;
} HashNode;

unsigned int hashFunction(char* str) {
    unsigned int hash = 5381;
    int c;

    while ((c = *str++))
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */

    return hash % 101;
}

HashNode* createHashNode(char* word) {
    Word newWord = {strdup(word), 1};
    HashNode* newNode = (HashNode*) malloc(sizeof(HashNode));

    newNode->data = newWord;
    newNode->next = NULL;

    return newNode;
}

void insertWord(HashNode** hashTable, char* word) {
    int index = hashFunction(word);
    HashNode* current = hashTable[index];

    if (current == NULL) {
        hashTable[index] = createHashNode(word);
    } else {
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = createHashNode(word);
    }
}

int main() {
    FILE* file = fopen("input.txt", "r");
    char buffer[1024];
    char* token;
    int wordCount = 0;
    HashNode* hashTable[101] = {NULL};

    if (file == NULL) {
        printf("Unable to open file\n");
        return 1;
    }

    while (fgets(buffer, sizeof(buffer), file)) {
        token = strtok(buffer, " \t.,;:!?\n");

        while (token != NULL) {
            for (int i = 0; token[i]; i++) {
                token[i] = tolower(token[i]);
            }

            insertWord(hashTable, token);
            wordCount++;
            token = strtok(NULL, " \t.,;:!?\n");
        }
    }

    fclose(file);

    printf("Word count: %d\n", wordCount);

    for (int i = 0; i < 101; i++) {
        if (hashTable[i] != NULL) {
            Word currentWord = hashTable[i]->data;
            printf("Word: %s, Frequency: %d\n", currentWord.word, currentWord.count);
            free(currentWord.word);
            free(hashTable[i]);
        }
    }

    return 0;
}