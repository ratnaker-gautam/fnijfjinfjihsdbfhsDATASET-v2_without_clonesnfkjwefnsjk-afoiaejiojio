//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define HASH_LENGTH 32
#define SALT_LENGTH 16

void generate_salt(char salt[SALT_LENGTH]) {
    srand(time(NULL));
    for (int i = 0; i < SALT_LENGTH; i++) {
        salt[i] = rand() % 62 + 'a'; // 'a' to 'z' and 'A' to 'Z'
    }
    salt[SALT_LENGTH - 1] = '\0'; // null terminate the salt
}

void hash_password(const char* password, const char* salt, char hash[HASH_LENGTH]) {
    int i = 0, j = 0;
    int len = strlen(password);
    char temp[len + SALT_LENGTH];
    strcpy(temp, password);
    strcat(temp, salt);

    for (i = 0; i < len + SALT_LENGTH; i++) {
        if (isalpha(temp[i])) {
            temp[i] = tolower(temp[i]);
        }
    }

    for (i = 0; i < len + SALT_LENGTH; i++) {
        hash[j] = temp[i];
        j++;
        if (j == HASH_LENGTH) {
            break;
        }
    }
}

int main() {
    char password[] = "my_password";
    char salt[SALT_LENGTH];
    char hash[HASH_LENGTH];

    generate_salt(salt);
    hash_password(password, salt, hash);

    printf("Password: %s\n", password);
    printf("Salt: %s\n", salt);
    printf("Hash: %s\n", hash);

    return 0;
}