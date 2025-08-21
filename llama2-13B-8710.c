//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PASSWORD_MAX_LENGTH 20
#define HASH_SIZE 1000

typedef struct {
    char *password;
    int hash[HASH_SIZE];
} user_t;

void init_password(user_t *user) {
    for (int i = 0; i < HASH_SIZE; i++) {
        user->hash[i] = rand() % 1000;
    }
}

int check_password(user_t *user, const char *password) {
    int flag = 0;
    for (int i = 0; i < HASH_SIZE; i++) {
        if (user->hash[i] == 0) {
            continue;
        }
        if (password[i] == '\0') {
            break;
        }
        if (user->hash[i] != (int)password[i]) {
            flag = 1;
            break;
        }
    }
    return flag;
}

void store_password(user_t *user, const char *password) {
    for (int i = 0; i < HASH_SIZE; i++) {
        user->hash[i] = (int)password[i];
    }
}

int main() {
    user_t user;
    init_password(&user);

    char password[] = "hello";
    store_password(&user, password);

    char test_password[] = "hello world";
    if (check_password(&user, test_password)) {
        printf("Password is correct\n");
    } else {
        printf("Password is incorrect\n");
    }

    return 0;
}