//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 32 // 256 bits

typedef struct {
    char data[HASH_SIZE]; // 256 bits
} hash_t;

// Function to generate hash from message
hash_t generate_hash(char* message) {
    hash_t hash = {0};

    // Initialize hash with random data
    for (int i = 0; i < HASH_SIZE; i++) {
        hash.data[i] = rand() % 256;
    }

    // Hash message
    for (int i = 0; i < strlen(message); i++) {
        hash.data[i % HASH_SIZE] ^= message[i];
    }

    return hash;
}

// Function to compare two hashes
int compare_hashes(hash_t* hash1, hash_t* hash2) {
    for (int i = 0; i < HASH_SIZE; i++) {
        if (hash1->data[i]!= hash2->data[i]) {
            return 0;
        }
    }
    return 1;
}

int main() {
    char message1[] = "Hello, world!";
    char message2[] = "Hello, world!";
    hash_t hash1 = generate_hash(message1);
    hash_t hash2 = generate_hash(message2);

    if (compare_hashes(&hash1, &hash2)) {
        printf("Messages are the same!\n");
    } else {
        printf("Messages are different!\n");
    }

    return 0;
}