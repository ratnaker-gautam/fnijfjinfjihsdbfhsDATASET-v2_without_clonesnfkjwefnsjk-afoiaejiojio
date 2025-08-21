//Falcon-180B DATASET v1.0 Category: Password management ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <openssl/sha.h>
#include <openssl/hmac.h>
#include <openssl/evp.h>

#define PASSWORD_LENGTH 64
#define SALT_LENGTH 8
#define HASH_LENGTH 64

int main() {
    char password[PASSWORD_LENGTH];
    char salt[SALT_LENGTH];
    char hash[HASH_LENGTH];

    srand(time(NULL));

    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        password[i] = rand() % 94 + 33; // ASCII code for '!' (33) to '~' (126)
    }

    for (int i = 0; i < SALT_LENGTH; i++) {
        salt[i] = rand() % 94 + 33;
    }

    SHA256_CTX ctx;
    SHA256_Init(&ctx);
    SHA256_Update(&ctx, password, PASSWORD_LENGTH);
    SHA256_Update(&ctx, salt, SALT_LENGTH);
    SHA256_Final(hash, &ctx);

    printf("Password: ");
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        printf("%c", password[i]);
    }
    printf("\n");

    printf("Salt: ");
    for (int i = 0; i < SALT_LENGTH; i++) {
        printf("%c", salt[i]);
    }
    printf("\n");

    printf("Hash: ");
    for (int i = 0; i < HASH_LENGTH; i++) {
        printf("%02x", (int)hash[i]);
    }
    printf("\n");

    return 0;
}