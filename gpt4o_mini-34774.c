//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// Enthusiastic hash function using a custom algorithm!
uint32_t custom_hash(const char *str) {
    uint32_t hash = 5381; // Start with a prime number!
    int c;

    // While we loop through each character in the string
    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + c; // hash * 33 + c
    }

    return hash; // Return the final computed hash!
}

// Function to display the hash in hexadecimal format
void print_hash(uint32_t hash) {
    printf("Your custom hash is: 0x%08x\n", hash);
}

// Function to take user input and generate its hash
void generate_hash_from_input() {
    char input[256]; // User input buffer

    // Prompting the user for input
    printf("Welcome to the Enthusiastic C Hash Generator!\n");
    printf("Please enter a string to hash: ");
    
    // Read user input safely
    if(fgets(input, sizeof(input), stdin) != NULL) {
        // Remove newline character if present
        input[strcspn(input, "\n")] = 0; 

        // Generate hash and display
        uint32_t hash = custom_hash(input);
        print_hash(hash);
    } else {
        printf("Error: Could not read input!\n");
    }
}

// Main function to start the program!
int main() {
    // Welcoming the user
    printf("====================================\n");
    printf("   Welcome to the Hashing Bonanza!  \n");
    printf("====================================\n");

    // Let's generate some enthusiasm!
    generate_hash_from_input();

    // Closing greetings
    printf("Thank you for using the Enthusiastic C Hash Generator!\n");
    printf("Your input was hashed; go spread the code love!\n");

    return 0; // Success!
}