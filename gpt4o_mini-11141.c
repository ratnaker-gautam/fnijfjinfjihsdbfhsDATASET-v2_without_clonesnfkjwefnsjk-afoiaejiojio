//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 256

// Function to compute the hash for a given input
unsigned int simple_hash(const char *str) {
    unsigned int hash = 0;
    while (*str) {
        hash = (hash << 5) + hash + *str; // hash * 31 + c
        str++;
    }
    return hash % HASH_SIZE;
}

// Function to print the hash table
void print_hash_table(unsigned int hash_table[]) {
    printf("\nHash Table:\n");
    for (int i = 0; i < HASH_SIZE; i++) {
        if (hash_table[i] != 0) {
            printf("Index: %d, Hash: %u\n", i, hash_table[i]);
        }
    }
}

// Function to find a collision in the hash table
void find_collision(unsigned int hash_table[]) {
    for (int i = 0; i < HASH_SIZE; i++) {
        for (int j = i + 1; j < HASH_SIZE; j++) {
            if (hash_table[i] == hash_table[j]) {
                printf("Collision found: Hash %u at Index %d and Index %d\n", hash_table[i], i, j);
            }
        }
    }
}

int main() {
    unsigned int hash_table[HASH_SIZE] = {0}; // Initialize hash table
    char input[1024]; // Buffer for user input

    printf("Welcome to the Simple Hash Generator!\n");
    
    while (1) {
        printf("\nEnter a string to hash (or 'exit' to quit): ");
        fgets(input, sizeof(input), stdin);
        
        // Remove the newline character from input
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "exit") == 0) {
            break; // Exit the loop if the user types 'exit'
        }

        unsigned int hash = simple_hash(input);
        printf("Hash for '%s' is: %u\n", input, hash);

        // Insert hash into the hash table
        hash_table[hash] = hash;

        // Print Hash Table
        print_hash_table(hash_table);
    }

    // Find and print any collisions
    find_collision(hash_table);

    printf("Goodbye!\n");
    return 0;
}