//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 10000
#define HASH_TABLE_SIZE 2003 // A prime number for better distribution

typedef struct Node {
    char word[MAX_WORD_LENGTH];
    struct Node* next;
} Node;

Node* hashTable[HASH_TABLE_SIZE];

unsigned long hash(const char* str) {
    unsigned long hash = 5381;
    int c;
    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + c; // hash * 33 + c
    }
    return hash % HASH_TABLE_SIZE;
}

void insertWord(const char* word) {
    unsigned long index = hash(word);
    Node* newNode = (Node*)malloc(sizeof(Node));
    strcpy(newNode->word, word);
    newNode->next = hashTable[index];
    hashTable[index] = newNode;
}

int findWord(const char* word) {
    unsigned long index = hash(word);
    Node* current = hashTable[index];
    while (current != NULL) {
        if (strcmp(current->word, word) == 0) {
            return 1; // Found
        }
        current = current->next;
    }
    return 0; // Not found
}

void loadDictionary(const char* fileName) {
    FILE* file = fopen(fileName, "r");
    if (!file) {
        perror("Could not open dictionary file");
        exit(EXIT_FAILURE);
    }

    char word[MAX_WORD_LENGTH];
    while (fgets(word, sizeof(word), file)) {
        word[strcspn(word, "\n")] = 0; // Remove newline character
        insertWord(word);
    }
    fclose(file);
}

void cleanup() {
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        Node* current = hashTable[i];
        while (current != NULL) {
            Node* toDelete = current;
            current = current->next;
            free(toDelete);
        }
    }
}

void checkSpelling(const char* text) {
    char word[MAX_WORD_LENGTH];
    const char* ptr = text;
    while (*ptr) {
        if (isalpha(*ptr)) {
            int len = 0;
            while (isalpha(*ptr) && len < MAX_WORD_LENGTH - 1) {
                word[len++] = *ptr++;
            }
            word[len] = '\0';
            if (!findWord(word)) {
                printf("Misspelled: %s\n", word);
            }
        } else {
            ptr++;
        }
    }
}

int main() {
    // Initialize hash table
    memset(hashTable, 0, sizeof(hashTable));

    // Load the dictionary
    loadDictionary("dictionary.txt");

    // Input text for spell checking
    printf("Enter text to spell check (end with Ctrl+D):\n");

    // Read from standard input until EOF
    char inputBuffer[1024];
    while (fgets(inputBuffer, sizeof(inputBuffer), stdin)) {
        checkSpelling(inputBuffer);
    }

    // Cleanup
    cleanup();
    return 0;
}