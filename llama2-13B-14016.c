//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PASSWORD_MAX_LENGTH 20
#define SALT_LENGTH 10

typedef struct {
    char password[PASSWORD_MAX_LENGTH + 1];
    char salt[SALT_LENGTH + 1];
} password_t;

void generate_password(password_t *pwd) {
    int i, j;
    for (i = 0; i < PASSWORD_MAX_LENGTH; i++) {
        pwd->password[i] = 'a' + (rand() % 26);
    }
    for (j = 0; j < SALT_LENGTH; j++) {
        pwd->salt[j] = 'a' + (rand() % 26);
    }
}

int verify_password(password_t *pwd, const char *input) {
    int i, j;
    for (i = 0; i < PASSWORD_MAX_LENGTH; i++) {
        if (pwd->password[i] != input[i]) {
            return 0;
        }
    }
    for (j = 0; j < SALT_LENGTH; j++) {
        if (pwd->salt[j] != input[PASSWORD_MAX_LENGTH + j]) {
            return 0;
        }
    }
    return 1;
}

int main() {
    password_t pwd;
    generate_password(&pwd);
    printf("Your password is: %s\n", pwd.password);
    printf("Please enter your password: ");
    char input[PASSWORD_MAX_LENGTH + 1];
    fgets(input, sizeof(input), stdin);
    if (verify_password(&pwd, input)) {
        printf("Correct password! You may now log in.\n");
    } else {
        printf("Incorrect password. Try again.\n");
    }
    return 0;
}