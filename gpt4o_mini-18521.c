//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define HASH_SIZE 256
#define PRIME_NUMBER 31

// Hash Function
uint32_t SimpleHash(const char *input) {
    uint32_t hash = 0;
    size_t length = strlen(input);

    for (size_t i = 0; i < length; i++) {
        hash = (hash * PRIME_NUMBER) + input[i];
    }

    return hash % HASH_SIZE;
}

// Function to read a string from user input
char *readInput() {
    char *input = malloc(1024);
    if (!input) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    printf("Enter a string to hash: ");
    if (fgets(input, 1024, stdin) == NULL) {
        fprintf(stderr, "Error reading input\n");
        free(input);
        exit(EXIT_FAILURE);
    }

    // Remove the newline character if it exists
    input[strcspn(input, "\n")] = '\0';
    
    return input;
}

// Function to display the hash value
void displayHash(uint32_t hash) {
    printf("Hash value: %u\n", hash);
}

// Main Function
int main() {
    char *input = readInput();
    uint32_t hashValue = SimpleHash(input);
    
    displayHash(hashValue);
    
    free(input);
    return 0;
}