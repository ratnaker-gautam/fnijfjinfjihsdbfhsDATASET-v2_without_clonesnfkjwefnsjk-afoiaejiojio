//Falcon2-11B DATASET v1.0 Category: Spell checking ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the size of the hash table
#define TABLE_SIZE 50000

// Define the hash function
unsigned int hash(const char *str) {
    unsigned int hash = 0;
    while (*str) {
        hash = (hash << 2) ^ *str++;
    }
    return hash % TABLE_SIZE;
}

// Define the struct for a hash table entry
struct Entry {
    char word[50];
    int count;
};

// Define the hash table
struct Entry table[TABLE_SIZE];

// Function to insert a word into the hash table
void insert(const char *word) {
    unsigned int hash_val = hash(word);
    struct Entry *entry = &table[hash_val];

    if (entry->count < TABLE_SIZE / 2) {
        strcpy(entry->word, word);
        entry->count++;
    }
}

// Function to check if a word is in the hash table
int check(const char *word) {
    unsigned int hash_val = hash(word);
    struct Entry *entry = &table[hash_val];

    if (entry->count > 0) {
        return 1;
    }
    return 0;
}

// Function to print the hash table
void print_table() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        struct Entry entry = table[i];
        if (entry.count > 0) {
            printf("(%s, %d)\n", entry.word, entry.count);
        }
    }
}

int main() {
    printf("Welcome to the C Spell Checking Program!\n");

    char word[100];
    while (fgets(word, sizeof(word), stdin)!= NULL) {
        if (word[0] == '#') {
            continue;
        }

        if (check(word)) {
            printf("Word '%s' is in the dictionary!\n", word);
        } else {
            printf("Word '%s' is not in the dictionary!\n", word);
        }
    }

    print_table();

    return 0;
}