//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 256

// Function prototypes
unsigned long simple_hash(const char *str);
void print_hash(const char *str);
void process_input();

int main() {
    process_input();
    return 0;
}

// A simple hash function to calculate the hash of a given string
unsigned long simple_hash(const char *str) {
    unsigned long hash = 5381; // Starting with a prime number
    int c;

    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + c; // hash * 33 + c
    }
    return hash % HASH_SIZE; // Modulo for the hash size
}

// Print the hash value for the given string
void print_hash(const char *str) {
    unsigned long hash = simple_hash(str);
    printf("Hash for '%s': %lu\n", str, hash);
}

// Process user input for hashing
void process_input() {
    char input[256];

    printf("Enter a string to hash (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove the newline character

        if (strcmp(input, "exit") == 0) {
            break;
        }

        print_hash(input);
    }
}