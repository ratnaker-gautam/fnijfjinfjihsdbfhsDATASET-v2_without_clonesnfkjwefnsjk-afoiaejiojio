//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define HASH_SIZE 32
#define BUFFER_SIZE 1024

typedef struct {
    uint8_t data[HASH_SIZE];
} Hash;

static void print_hash(Hash* hash) {
    for (int i = 0; i < HASH_SIZE; i++) {
        printf("%02x", hash->data[i]);
    }
    printf("\n");
}

// Simple XOR-based hash function for demonstration
void simple_hash(const uint8_t* input, size_t length, Hash* output) {
    uint8_t hash[HASH_SIZE] = {0};
    
    for (size_t i = 0; i < length; i++) {
        hash[i % HASH_SIZE] ^= input[i];
    }
    
    memcpy(output->data, hash, HASH_SIZE);
}

void configure_hash_function(void (*hash_func)(const uint8_t*, size_t, Hash*)){
    printf("Configuring hash function...\n");
    // Here you could potentially change the implementation to another function,
    // for the purpose of this example it remains simple_hash.
}

void read_input(char* buffer, size_t size) {
    printf("Enter the input string (max length %zu): ", size - 1);
    fgets(buffer, size, stdin);
    buffer[strcspn(buffer, "\n")] = 0; // Remove newline character
}

int main() {
    char input[BUFFER_SIZE];
    Hash hash_result;

    printf("Welcome to the Simple Cryptographic Hash Function Example!\n");
    read_input(input, BUFFER_SIZE);

    // Configure the hash function if necessary
    configure_hash_function(simple_hash);
    
    // Generate hash
    simple_hash((uint8_t*)input, strlen(input), &hash_result);
    
    // Print the hash result
    printf("Hash Result: ");
    print_hash(&hash_result);

    return 0;
}