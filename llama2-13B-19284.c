//LLAMA2-13B DATASET v1.0 Category: Recursive ; Style: secure
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define PASSWORD_LENGTH 20
#define MAX_GUESS 10

struct user {
    char password[PASSWORD_LENGTH];
    int attempts;
};

void init_user(struct user *user) {
    user->password[0] = '\0';
    user->attempts = 0;
}

void set_password(struct user *user, char *password) {
    strcpy(user->password, password);
}

int check_password(struct user *user, char *guess) {
    int i;
    for (i = 0; i < PASSWORD_LENGTH; i++) {
        if (user->password[i] != guess[i]) {
            return 0;
        }
    }
    return 1;
}

void increase_attempts(struct user *user) {
    user->attempts++;
}

void print_result(struct user *user) {
    if (user->attempts >= MAX_GUESS) {
        printf("Incorrect password. Access denied.\n");
    } else {
        printf("Password correct. Access granted.\n");
    }
}

int main() {
    struct user user;
    init_user(&user);

    char password[] = "SecretPassword";
    set_password(&user, password);

    char guess[PASSWORD_LENGTH];
    printf("Enter your guess: ");
    fgets(guess, PASSWORD_LENGTH, stdin);

    if (check_password(&user, guess)) {
        print_result(&user);
    } else {
        increase_attempts(&user);
        printf("Incorrect guess. Try again.\n");
    }

    return 0;
}