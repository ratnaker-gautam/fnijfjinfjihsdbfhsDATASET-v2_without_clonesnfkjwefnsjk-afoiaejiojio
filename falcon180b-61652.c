//Falcon-180B DATASET v1.0 Category: Password management ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_USERS 100
#define MAX_PASSWORD_LENGTH 32
#define HASH_LENGTH 64

typedef struct {
    char username[MAX_USERS];
    char password[MAX_PASSWORD_LENGTH];
    unsigned char hash[HASH_LENGTH];
} user_t;

void generate_hash(char *password, unsigned char *hash) {
    int i;
    unsigned char salt[16] = {0};
    for (i = 0; i < 16; i++) {
        salt[i] = rand() % 256;
    }
    unsigned char password_hash[HASH_LENGTH];
    strcpy((char *)password_hash, password);
    strcat((char *)password_hash, (char *)salt);
    SHA256((unsigned char *)password_hash, strlen((char *)password_hash), hash);
}

int main() {
    int i, j, n;
    char input[MAX_USERS];
    user_t users[MAX_USERS];

    srand(time(NULL));

    for (i = 0; i < MAX_USERS; i++) {
        strcpy(users[i].username, "user");
        strcpy(users[i].password, "");
        generate_hash(users[i].password, users[i].hash);
    }

    while (1) {
        printf("Enter username: ");
        scanf("%s", input);
        for (i = 0; i < MAX_USERS; i++) {
            if (strcmp(input, users[i].username) == 0) {
                printf("Enter password: ");
                scanf("%s", users[i].password);
                generate_hash(users[i].password, users[i].hash);
                printf("Password updated.\n");
                break;
            }
        }
        if (i == MAX_USERS) {
            printf("User not found.\n");
        }
    }

    return 0;
}