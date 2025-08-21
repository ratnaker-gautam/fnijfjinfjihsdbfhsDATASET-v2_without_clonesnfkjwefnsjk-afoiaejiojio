//Falcon-180B DATASET v1.0 Category: Password management ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <openssl/sha.h>

#define MAX_PASSWORDS 100
#define PASSWORD_LENGTH 20
#define SALT_LENGTH 16

typedef struct {
    char password[PASSWORD_LENGTH];
    time_t created_at;
} Password;

void generate_salt(char salt[SALT_LENGTH]) {
    for (int i = 0; i < SALT_LENGTH; i++) {
        salt[i] = 'a' + rand() % 26;
    }
}

void hash_password(const char *password, char hash[SHA256_DIGEST_LENGTH]) {
    SHA256_CTX ctx;
    SHA256_Init(&ctx);
    SHA256_Update(&ctx, password, strlen(password));
    SHA256_Final(hash, &ctx);
}

int compare_password(const char *password, const char *hash) {
    unsigned char digest[SHA256_DIGEST_LENGTH];
    hash_password(password, digest);
    return!memcmp(digest, hash, SHA256_DIGEST_LENGTH);
}

int main() {
    srand(time(NULL));

    Password passwords[MAX_PASSWORDS];
    int num_passwords = 0;

    while (num_passwords < MAX_PASSWORDS) {
        printf("Enter a password: ");
        char password[PASSWORD_LENGTH];
        fgets(password, sizeof(password), stdin);
        password[strcspn(password, "\n")] = '\0';

        if (strlen(password) == PASSWORD_LENGTH) {
            char salt[SALT_LENGTH];
            generate_salt(salt);

            char hash[SHA256_DIGEST_LENGTH];
            hash_password(password, hash);

            strncpy(passwords[num_passwords].password, password, PASSWORD_LENGTH);
            strncpy(passwords[num_passwords].password + PASSWORD_LENGTH, salt, SALT_LENGTH);
            passwords[num_passwords].created_at = time(NULL);

            num_passwords++;
        } else {
            printf("Password must be exactly %d characters.\n", PASSWORD_LENGTH);
        }
    }

    printf("Passwords:\n");
    for (int i = 0; i < num_passwords; i++) {
        printf("%s\n", passwords[i].password);
    }

    return 0;
}