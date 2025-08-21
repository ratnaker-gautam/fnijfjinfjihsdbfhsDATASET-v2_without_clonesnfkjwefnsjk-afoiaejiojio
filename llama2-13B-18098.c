//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <utime.h>

#define MAX_PASSWORDS 10
#define MAX_ATTEMPTS 3

struct password {
    char *name;
    char *password;
};

struct password passwords[MAX_PASSWORDS];
int attempts = 0;

void add_password(char *name, char *password) {
    passwords[attempts].name = name;
    passwords[attempts].password = password;
    attempts++;
}

int check_password(char *name) {
    int i;
    for (i = 0; i < attempts; i++) {
        if (strcmp(name, passwords[i].name) == 0) {
            if (strcmp(name, passwords[i].password) == 0) {
                return 1;
            }
        }
    }
    return 0;
}

void change_password(char *old_password, char *new_password) {
    int i;
    for (i = 0; i < attempts; i++) {
        if (strcmp(old_password, passwords[i].password) == 0) {
            passwords[i].password = new_password;
            break;
        }
    }
}

int main() {
    char *passwords[] = {"password1", "password2", "password3"};
    char *old_password = "password1";
    char *new_password = "new_password";

    add_password("user1", "password1");
    add_password("user2", "password2");
    add_password("user3", "password3");

    if (check_password("user1")) {
        printf("Logged in as user1\n");
    } else {
        printf("Incorrect password\n");
    }

    if (check_password("user2")) {
        printf("Logged in as user2\n");
    } else {
        printf("Incorrect password\n");
    }

    if (check_password("user3")) {
        printf("Logged in as user3\n");
    } else {
        printf("Incorrect password\n");
    }

    change_password(old_password, new_password);

    if (check_password("user1")) {
        printf("Logged in as user1 with new password\n");
    } else {
        printf("Incorrect password\n");
    }

    if (check_password("user2")) {
        printf("Logged in as user2 with new password\n");
    } else {
        printf("Incorrect password\n");
    }

    if (check_password("user3")) {
        printf("Logged in as user3 with new password\n");
    } else {
        printf("Incorrect password\n");
    }

    return 0;
}