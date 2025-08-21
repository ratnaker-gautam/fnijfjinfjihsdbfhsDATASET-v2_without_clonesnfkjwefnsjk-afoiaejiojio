//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 10000
#define HASH_TABLE_SIZE 199

typedef struct Node {
    char word[MAX_WORD_LENGTH];
    struct Node* next;
} Node;

Node* hashTable[HASH_TABLE_SIZE];

int hashFunction(const char* word) {
    int hash = 0;
    while (*word) {
        hash = (hash << 5) + *word; // Simple hash function
        word++;
    }
    return hash % HASH_TABLE_SIZE;
}

void insertToHashTable(const char* word) {
    int index = hashFunction(word);
    Node* newNode = (Node*)malloc(sizeof(Node));
    strcpy(newNode->word, word);
    newNode->next = hashTable[index];
    hashTable[index] = newNode;
}

int checkWordExists(const char* word) {
    int index = hashFunction(word);
    Node* current = hashTable[index];
    while (current != NULL) {
        if (strcmp(current->word, word) == 0) {
            return 1; // Word exists
        }
        current = current->next;
    }
    return 0; // Word does not exist
}

void loadDictionary(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open dictionary file");
        exit(EXIT_FAILURE);
    }

    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%s", word) != EOF) {
        insertToHashTable(word);
    }
    fclose(file);
}

void freeHashTable() {
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        Node* current = hashTable[i];
        while (current != NULL) {
            Node* temp = current;
            current = current->next;
            free(temp);
        }
        hashTable[i] = NULL;
    }
}

void toLowercase(char* word) {
    for (int i = 0; word[i]; i++) {
        word[i] = tolower(word[i]);
    }
}

void spellCheckFile(const char* inputFile, const char* outputFile) {
    FILE* inFile = fopen(inputFile, "r");
    FILE* outFile = fopen(outputFile, "w");
    if (inFile == NULL || outFile == NULL) {
        perror("Could not open input or output file");
        exit(EXIT_FAILURE);
    }

    char word[MAX_WORD_LENGTH];
    while (fscanf(inFile, "%s", word) != EOF) {
        char originalWord[MAX_WORD_LENGTH];
        strcpy(originalWord, word);
        toLowercase(word);
        if (!checkWordExists(word)) {
            fprintf(outFile, "Misspelled word: %s\n", originalWord);
        }
    }

    fclose(inFile);
    fclose(outFile);
}

int main(int argc, char* argv[]) {
    if (argc != 4) {
        printf("Usage: %s <dictionary file> <input file> <output file>\n", argv[0]);
        return 1;
    }

    const char* dictionaryFile = argv[1];
    const char* inputFile = argv[2];
    const char* outputFile = argv[3];

    // Initialize hash table
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        hashTable[i] = NULL;
    }

    // Load dictionary words into the hash table
    loadDictionary(dictionaryFile);

    // Spell check the input file and write results to the output file
    spellCheckFile(inputFile, outputFile);

    // Free memory allocated for the hash table
    freeHashTable();

    printf("Spell checking completed. Check the output file: %s\n", outputFile);

    return 0;
}