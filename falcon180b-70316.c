//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define HASH_LENGTH 64 // Length of the hash in bytes
#define HASH_WIDTH 16 // Length of the hash in hexadecimal characters

typedef struct {
    unsigned char data[HASH_LENGTH]; // The hash value
} Hash;

void hash_init(Hash* hash) {
    memset(hash->data, 0, HASH_LENGTH);
}

void hash_update(Hash* hash, const void* data, size_t len) {
    unsigned char* hash_data = (unsigned char*)hash->data;
    const unsigned char* input_data = (const unsigned char*)data;
    size_t i = 0;
    while (i < len) {
        hash_data[i % HASH_LENGTH] ^= input_data[i];
        i++;
    }
}

void hash_final(Hash* hash, char* hex_hash) {
    unsigned char* hash_data = (unsigned char*)hash->data;
    char* hex_ptr = hex_hash;
    for (int i = 0; i < HASH_LENGTH; i++) {
        sprintf(hex_ptr, "%02x", hash_data[i]);
        hex_ptr += 2;
    }
}

int main() {
    Hash hash;
    hash_init(&hash);

    const char* message = "This is a secret message that needs to be hashed.";
    hash_update(&hash, message, strlen(message));

    char hex_hash[HASH_WIDTH + 1] = {0};
    hash_final(&hash, hex_hash);

    printf("Message: %s\n", message);
    printf("Hash: %s\n", hex_hash);

    return 0;
}