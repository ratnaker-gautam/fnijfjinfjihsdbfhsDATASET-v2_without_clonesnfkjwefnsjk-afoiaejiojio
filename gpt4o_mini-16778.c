//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define HASH_TABLE_SIZE 1000

// Struct to store each word and its frequency
typedef struct WordCount {
    char word[MAX_WORD_LENGTH];
    int count;
    struct WordCount *next; // to handle collisions with chaining
} WordCount;

// Hash function to compute the index for a word
unsigned long hash(const char *word) {
    unsigned long hash = 5381;
    int c;
    while ((c = *word++)) {
        hash = ((hash << 5) + hash) + c; // hash * 33 + c
    }
    return hash % HASH_TABLE_SIZE;
}

// Function to convert input to lowercase
void to_lowercase(char *word) {
    for (int i = 0; word[i]; i++) {
        word[i] = tolower(word[i]);
    }
}

// Function to insert or update the word in the hash table
void insert(WordCount **hashTable, const char *word) {
    unsigned long index = hash(word);
    WordCount *entry = hashTable[index];

    // Look for the word in the hash table
    while (entry != NULL) {
        if (strcmp(entry->word, word) == 0) {
            entry->count++;
            return;
        }
        entry = entry->next;
    }

    // If the word was not found, create a new entry
    WordCount *newEntry = (WordCount *)malloc(sizeof(WordCount));
    strcpy(newEntry->word, word);
    newEntry->count = 1;
    newEntry->next = hashTable[index];
    hashTable[index] = newEntry;
}

// Function to free the hash table
void free_hash_table(WordCount **hashTable) {
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        WordCount *entry = hashTable[i];
        while (entry != NULL) {
            WordCount *temp = entry;
            entry = entry->next;
            free(temp);
        }
    }
}

// Function to print the word frequency counts
void print_word_counts(WordCount **hashTable) {
    printf("\nWord Frequency Counts:\n");
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        WordCount *entry = hashTable[i];
        while (entry != NULL) {
            printf("%s: %d\n", entry->word, entry->count);
            entry = entry->next;
        }
    }
}

int main() {
    WordCount *hashTable[HASH_TABLE_SIZE] = {0};
    char word[MAX_WORD_LENGTH];
    FILE *file = fopen("input.txt", "r");

    if (file == NULL) {
        fprintf(stderr, "Error opening file.\n");
        return EXIT_FAILURE;
    }

    while (fscanf(file, "%99s", word) == 1) {
        to_lowercase(word);
        // Remove punctuations from words
        char cleanWord[MAX_WORD_LENGTH];
        int j = 0;
        for (int i = 0; word[i] != '\0'; i++) {
            if (isalpha(word[i])) {
                cleanWord[j++] = word[i];
            }
        }
        cleanWord[j] = '\0';
        if (strlen(cleanWord) > 0) {
            insert(hashTable, cleanWord);
        }
    }

    fclose(file);

    // Print the frequencies of the words
    print_word_counts(hashTable);

    // Free up the memory
    free_hash_table(hashTable);
    return EXIT_SUCCESS;
}