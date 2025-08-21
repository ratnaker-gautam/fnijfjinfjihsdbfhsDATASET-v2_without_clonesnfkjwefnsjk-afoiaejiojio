//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// Let's make our own cheerful little hash function!

#define HASH_SIZE 256

// A structure to hold our hash state
typedef struct {
    uint32_t state[8]; // SHA-256 hasher state
    uint64_t count; // Bit count
    unsigned char buffer[64]; // Input buffer for the current block
} HashState;

// Function prototypes
void hash_init(HashState *hash);
void hash_update(HashState *hash, const unsigned char *data, size_t len);
void hash_final(HashState *hash, unsigned char *digest);
void hash_transform(HashState *hash, const unsigned char *data);
void print_hash(unsigned char *hash);

int main() {
    HashState hash;
    unsigned char digest[HASH_SIZE];
    const char *input_str = "Hello, wonderful world! Let's create a cheerful hash!";
 
    hash_init(&hash); // Initialize the hash state
    hash_update(&hash, (unsigned char *)input_str, strlen(input_str)); // Update with the input string
    hash_final(&hash, digest); // Finalize the hash

    printf("Hash for the input \"%s\" is:\n", input_str);
    print_hash(digest); // Print the final hash output
    
    return 0;
}

void hash_init(HashState *hash) {
    // Initialize the hash state with the initial values
    hash->state[0] = 0x6a09e667;
    hash->state[1] = 0xbb67ae85;
    hash->state[2] = 0x3c6ef372;
    hash->state[3] = 0xa54ff53a;
    hash->state[4] = 0x510e527f;
    hash->state[5] = 0x9b05688c;
    hash->state[6] = 0x1f83d9ab;
    hash->state[7] = 0x5be0cd19;
    hash->count = 0;
    memset(hash->buffer, 0, sizeof(hash->buffer));
    printf("Hash state initialized cheerfully! 😊\n");
}

void hash_update(HashState *hash, const unsigned char *data, size_t len) {
    size_t i = 0;

    while (len > 0) {
        size_t to_copy = (len < (64 - (hash->count % 64))) ? len : (64 - (hash->count % 64));
        memcpy(hash->buffer + (hash->count % 64), data + i, to_copy);
        hash->count += to_copy * 8; // Update bit count
        i += to_copy;
        len -= to_copy;

        if ((hash->count % 512) == 0) {
            hash_transform(hash, hash->buffer);
        }
    }
    printf("Updated hash with data successfully! 🎉\n");
}

void hash_final(HashState *hash, unsigned char *digest) {
    size_t buffer_index = hash->count / 8 % 64;
    hash->buffer[buffer_index] = 0x80; // Append a single '1' bit

    if (buffer_index < 56) {
        memset(hash->buffer + buffer_index + 1, 0, 56 - buffer_index - 1);
    } else {
        memset(hash->buffer + buffer_index + 1, 0, 64 - buffer_index - 1);
        hash_transform(hash, hash->buffer);
        memset(hash->buffer, 0, 56);
    }

    *(uint64_t *)(hash->buffer + 56) = 0; // Append length
    *(uint64_t *)(hash->buffer + 56) = (hash->count); // Length in bits

    hash_transform(hash, hash->buffer);
    
    // Copy the final hash to the digest array
    for (int i = 0; i < 8; ++i) {
        digest[i * 4 + 0] = (hash->state[i] >> 24) & 0xff;
        digest[i * 4 + 1] = (hash->state[i] >> 16) & 0xff;
        digest[i * 4 + 2] = (hash->state[i] >> 8) & 0xff;
        digest[i * 4 + 3] = (hash->state[i] >> 0) & 0xff;
    }

    printf("Hashing complete! Time to celebrate! 🎊\n");
}

void hash_transform(HashState *hash, const unsigned char *data) {
    // A basic stub to illustrate hash transformation 
    // (In reality, this would contain the SHA-256 transformation logic)
    for (size_t i = 0; i < 64; ++i) {
        hash->state[i % 8] ^= data[i % 64]; // Simple XOR operation for demonstration
    }
    printf("Hash transformation was joyful! 🎈\n");
}

void print_hash(unsigned char *hash) {
    for (int i = 0; i < 32; ++i) { // SHA-256 produces a 256-bit (32-byte) hash
        printf("%02x", hash[i]);
    }
    printf("\n");
}