//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define HASH_SIZE 256

// Function to normalize input
void normalize_input(const char *input, char *normalized) {
    int i = 0, j = 0;
    while (input[i]) {
        if (isalpha(input[i]) || isdigit(input[i])) {
            normalized[j++] = tolower(input[i]);
        }
        i++;
    }
    normalized[j] = '\0';
}

// Simple hash function inspired by Holmes
unsigned long hash(const char *str) {
    unsigned long hash = 5381;
    int c;

    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + c; // hash * 33 + c
    }

    return hash % HASH_SIZE;
}

// Function to display the hash in a more Holmesian way
void display_hash(const char *input) {
    char normalized[256];
    normalize_input(input, normalized);
    
    unsigned long hashed_value = hash(normalized);

    printf("Bah! A matter of great importance, my dear Watson!\n");
    printf("Input is: \"%s\"\n", input);
    printf("Normalized input: \"%s\"\n", normalized);
    printf("Computed hash value: %lu\n", hashed_value);
    printf("A most intriguing deduction indeed!\n");
}

int main() {
    // Introduce the mysterious case
    printf("A most curious case has arrived at our doorstep...\n");

    // Example inputs
    const char *example_inputs[] = {
        "Elementary, my dear Watson!",
        "The game is afoot.",
        "To a great mind, nothing is little.",
        "When you have eliminated the impossible, whatever remains, however improbable, must be the truth."
    };

    size_t input_count = sizeof(example_inputs) / sizeof(example_inputs[0]);

    for (size_t i = 0; i < input_count; i++) {
        display_hash(example_inputs[i]);
        printf("\n");
    }

    // Intrigue continues
    printf("Ah, the beauty of deduction and cryptography entwined!\n");
    printf("May our adventures in algorithms never cease!\n");

    return 0;
}