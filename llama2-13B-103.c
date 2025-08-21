//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PASSWORDS 10
#define MAX_ATTEMPTS 3

struct password {
    char *username;
    char *password;
};

struct romantic_password {
    char *nickname;
    char *password;
    char *description;
};

void add_password(struct romantic_password *passwords, int *count, char *username, char *password, char *description) {
    passwords[(*count)++] = (struct romantic_password) {
        .nickname = username,
        .password = password,
        .description = description
    };
}

int check_password(struct romantic_password *passwords, int count, char *username, char *password) {
    for (int i = 0; i < count; i++) {
        if (strcmp(passwords[i].nickname, username) == 0 && strcmp(passwords[i].password, password) == 0) {
            return 1;
        }
    }
    return 0;
}

int main() {
    struct romantic_password passwords[MAX_PASSWORDS];
    int count = 0;

    // Add passwords
    add_password(passwords, &count, "jane", "secret", "Jane's secret password");
    add_password(passwords, &count, "john", "qwerty", "John's typewriter password");
    add_password(passwords, &count, "mary", "love", "Mary's love password");

    // Check passwords
    if (check_password(passwords, count, "jane", "secret")) {
        printf("Jane's password is correct\n");
    } else {
        printf("Jane's password is incorrect\n");
    }

    if (check_password(passwords, count, "john", "qwerty")) {
        printf("John's password is correct\n");
    } else {
        printf("John's password is incorrect\n");
    }

    if (check_password(passwords, count, "mary", "love")) {
        printf("Mary's password is correct\n");
    } else {
        printf("Mary's password is incorrect\n");
    }

    return 0;
}