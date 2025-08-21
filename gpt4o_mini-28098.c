//GPT-4o-mini DATASET v1.0 Category: Cryptographic hash function ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/md5.h>

#define MAX_USERNAME_LEN 50
#define MAX_SECRET_LEN 100
#define HASH_LENGTH 33

void hash_input(const char *username, const char *secret, char *outputBuffer) {
    unsigned char digest[MD5_DIGEST_LENGTH];
    char combined[MAX_USERNAME_LEN + MAX_SECRET_LEN + 1];
    
    // Concatenate username and secret
    snprintf(combined, sizeof(combined), "%s:%s", username, secret);

    // Perform MD5 hashing
    MD5((unsigned char*)combined, strlen(combined), digest);
    
    // Convert hash to hexadecimal string
    for (int i = 0; i < MD5_DIGEST_LENGTH; ++i) {
        snprintf(&outputBuffer[i * 2], HASH_LENGTH, "%02x", (unsigned int)digest[i]);
    }
}

int main() {
    char username[MAX_USERNAME_LEN];
    char secret[MAX_SECRET_LEN];
    char hashOutput[HASH_LENGTH];

    printf("Welcome to the Multiplayer Hashing Game!\n");
    printf("Players will input their usernames and secrets to generate a unique hash.\n");
    
    while (1) {
        printf("\nEnter your username (or type 'exit' to quit): ");
        fgets(username, sizeof(username), stdin);
        
        // Remove trailing newline character from username
        username[strcspn(username, "\n")] = 0;

        if (strcmp(username, "exit") == 0) {
            printf("Exiting the game. Goodbye!\n");
            break;
        }

        printf("Enter your secret: ");
        fgets(secret, sizeof(secret), stdin);
        
        // Remove trailing newline character from secret
        secret[strcspn(secret, "\n")] = 0;

        // Create the hash
        hash_input(username, secret, hashOutput);

        // Display the result
        printf("Hash for [%s:%s] is: %s\n", username, secret, hashOutput);
    }

    return 0;
}