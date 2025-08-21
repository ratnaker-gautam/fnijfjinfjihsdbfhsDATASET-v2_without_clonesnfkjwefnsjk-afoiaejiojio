//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <openssl/sha.h>

// Function to generate a unique cryptographic hash for a given string
char* generateHash(char* input) {
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256_CTX ctx;
    SHA256_Init(&ctx);
    SHA256_Update(&ctx, input, strlen(input));
    SHA256_Final(hash, &ctx);
    char hex[SHA256_DIGEST_LENGTH * 2 + 1];
    for (int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        sprintf(&hex[i * 2], "%02x", hash[i]);
    }
    hex[SHA256_DIGEST_LENGTH * 2] = '\0';
    return strdup(hex);
}

// Function to compare two cryptographic hashes
int compareHashes(char* hash1, char* hash2) {
    return strcmp(hash1, hash2) == 0;
}

// Function to handle a player's turn in the game
void playerTurn(char* username, char* input, char* previousHash) {
    char* hash = generateHash(input);
    if (compareHashes(hash, previousHash)) {
        printf("%s's turn was successful. The new hash is: %s\n", username, hash);
    } else {
        printf("%s's turn was unsuccessful. The new hash is: %s\n", username, hash);
    }
}

int main() {
    // Initialize OpenSSL
    OPENSSL_init_ssl(0, NULL);
    OPENSSL_init_crypto(0, NULL);

    // Generate a random seed for the hash function
    srand(time(NULL));

    // Initialize the first player's hash
    char* previousHash = strdup("0000000000000000000000000000000000000000000000000000000000000000");

    // Loop through each player's turn
    int numPlayers = 4;
    for (int i = 1; i <= numPlayers; i++) {
        char* username = malloc(10 * sizeof(char));
        sprintf(username, "Player%d", i);
        printf("%s's turn:\n", username);
        char input[100];
        printf("Enter your input: ");
        scanf("%s", input);
        playerTurn(username, input, previousHash);
        free(username);
    }

    // Clean up OpenSSL
    OPENSSL_cleanup();

    return 0;
}