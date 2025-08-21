//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: satisfied
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define HASH_SIZE 1024
#define SALT_SIZE 32

typedef struct {
    char *username;
    char *password;
    unsigned char hash[HASH_SIZE];
    unsigned char salt[SALT_SIZE];
} user_info;

void init_hash(user_info *user);
void hash_password(user_info *user, const char *password);
void verify_password(user_info *user, const char *password);
void store_user(user_info *user);
void retrieve_user(user_info *user);

int main() {
    user_info user;
    init_hash(&user);

    printf("Welcome to PwnMaster!\n");
    printf("Enter your username: ");
    scanf("%s", user.username);
    printf("Enter your password: ");
    scanf("%s", user.password);
    hash_password(&user, user.password);

    store_user(&user);

    printf("Your username: %s\n", user.username);
    printf("Your password: %s\n", user.password);

    retrieve_user(&user);

    return 0;
}

void init_hash(user_info *user) {
    for (int i = 0; i < HASH_SIZE; i++) {
        user->hash[i] = (i % 2 == 0) ? 0xaa : 0xbb;
    }

    for (int i = 0; i < SALT_SIZE; i++) {
        user->salt[i] = (i % 2 == 0) ? 0xcc : 0xee;
    }
}

void hash_password(user_info *user, const char *password) {
    int i, j;
    for (i = 0; i < strlen(password); i++) {
        for (j = 0; j < HASH_SIZE; j++) {
            user->hash[j] = (user->hash[j] ^ password[i]) & 0xff;
        }
    }
}

void verify_password(user_info *user, const char *password) {
    int i, j;
    for (i = 0; i < strlen(password); i++) {
        for (j = 0; j < HASH_SIZE; j++) {
            if (user->hash[j] ^= password[i]) break;
        }
        if (j == HASH_SIZE) {
            printf("Invalid password!\n");
            return;
        }
    }
    printf("Valid password!\n");
}

void store_user(user_info *user) {
    int i;
    for (i = 0; i < HASH_SIZE; i++) {
        printf("%02x", user->hash[i]);
    }
    printf("\n");
}

void retrieve_user(user_info *user) {
    int i;
    for (i = 0; i < HASH_SIZE; i++) {
        user->hash[i] = (int)strtol(NULL, NULL, 16);
    }
}