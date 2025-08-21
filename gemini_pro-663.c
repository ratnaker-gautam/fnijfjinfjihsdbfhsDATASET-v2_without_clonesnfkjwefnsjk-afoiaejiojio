//GEMINI-pro DATASET v1.0 Category: Cryptographic hash function ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the hash function types
enum hash_type {
    MD5,
    SHA1,
    SHA256,
    SHA512
};

// Define the hash function algorithms
char *hash_algorithms[] = {
    "md5",
    "sha1",
    "sha256",
    "sha512"
};

// Define the hash function sizes
int hash_sizes[] = {
    16,
    20,
    32,
    64
};

// Define the hash function contexts
typedef struct {
    unsigned int state[5];
    unsigned int count[2];
    unsigned char buffer[64];
} MD5_CTX;

typedef struct {
    unsigned int state[5];
    unsigned int count[2];
    unsigned char buffer[64];
} SHA1_CTX;

typedef struct {
    unsigned int state[8];
    unsigned int count[2];
    unsigned char buffer[64];
} SHA256_CTX;

typedef struct {
    unsigned long long state[8];
    unsigned long long count[2];
    unsigned char buffer[128];
} SHA512_CTX;

// Define the hash function initialization functions
void MD5_Init(MD5_CTX *context);
void SHA1_Init(SHA1_CTX *context);
void SHA256_Init(SHA256_CTX *context);
void SHA512_Init(SHA512_CTX *context);

// Define the hash function update functions
void MD5_Update(MD5_CTX *context, const unsigned char *data, unsigned int len);
void SHA1_Update(SHA1_CTX *context, const unsigned char *data, unsigned int len);
void SHA256_Update(SHA256_CTX *context, const unsigned char *data, unsigned int len);
void SHA512_Update(SHA512_CTX *context, const unsigned char *data, unsigned int len);

// Define the hash function finalization functions
void MD5_Final(unsigned char *digest, MD5_CTX *context);
void SHA1_Final(unsigned char *digest, SHA1_CTX *context);
void SHA256_Final(unsigned char *digest, SHA256_CTX *context);
void SHA512_Final(unsigned char *digest, SHA512_CTX *context);

// Define the hash function functions
char *hash(const char *data, enum hash_type type);

// Main function
int main(int argc, char *argv[]) {
    // Check the number of arguments
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <data> [<type>]\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Get the data to hash
    const char *data = argv[1];

    // Get the hash type
    enum hash_type type = MD5;
    if (argc >= 3) {
        for (int i = 0; i < sizeof(hash_algorithms) / sizeof(char *); i++) {
            if (strcmp(argv[2], hash_algorithms[i]) == 0) {
                type = i;
                break;
            }
        }
    }

    // Hash the data
    char *digest = hash(data, type);

    // Print the hash
    printf("%s\n", digest);

    // Free the hash
    free(digest);

    return EXIT_SUCCESS;
}

// Hash function
char *hash(const char *data, enum hash_type type) {
    // Allocate memory for the hash
    char *digest = malloc(hash_sizes[type] * 2 + 1);
    if (digest == NULL) {
        fprintf(stderr, "Error: Could not allocate memory for the hash.\n");
        return NULL;
    }

    // Initialize the hash context
    switch (type) {
        case MD5:
            MD5_CTX md5_context;
            MD5_Init(&md5_context);
            MD5_Update(&md5_context, (const unsigned char *)data, strlen(data));
            MD5_Final((unsigned char *)digest, &md5_context);
            break;
        case SHA1:
            SHA1_CTX sha1_context;
            SHA1_Init(&sha1_context);
            SHA1_Update(&sha1_context, (const unsigned char *)data, strlen(data));
            SHA1_Final((unsigned char *)digest, &sha1_context);
            break;
        case SHA256:
            SHA256_CTX sha256_context;
            SHA256_Init(&sha256_context);
            SHA256_Update(&sha256_context, (const unsigned char *)data, strlen(data));
            SHA256_Final((unsigned char *)digest, &sha256_context);
            break;
        case SHA512:
            SHA512_CTX sha512_context;
            SHA512_Init(&sha512_context);
            SHA512_Update(&sha512_context, (const unsigned char *)data, strlen(data));
            SHA512_Final((unsigned char *)digest, &sha512_context);
            break;
    }

    // Convert the hash to a string
    for (int i = 0; i < hash_sizes[type]; i++) {
        sprintf(digest + i * 2, "%02x", (unsigned char)digest[i]);
    }

    // Return the hash
    return digest;
}