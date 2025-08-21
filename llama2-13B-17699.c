//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PASSWORDS 10
#define MAX_ATTEMPTS 3

struct password {
    char *username;
    char *password;
};

struct password passwords[MAX_PASSWORDS];
int attempts = 0;

void init_passwords() {
    int i;
    for (i = 0; i < MAX_PASSWORDS; i++) {
        passwords[i].username = NULL;
        passwords[i].password = NULL;
    }
}

void add_password(char *username, char *password) {
    int i;
    for (i = 0; i < MAX_PASSWORDS; i++) {
        if (passwords[i].username == NULL || passwords[i].password == NULL) {
            break;
        }
    }
    if (i == MAX_PASSWORDS) {
        printf("Oops! Maximum number of passwords reached!\n");
        return;
    }
    passwords[i].username = username;
    passwords[i].password = password;
}

int check_password(char *username, char *password) {
    int i;
    for (i = 0; i < MAX_PASSWORDS; i++) {
        if (passwords[i].username == username && passwords[i].password == password) {
            return 1;
        }
    }
    return 0;
}

void reset_passwords() {
    int i;
    for (i = 0; i < MAX_PASSWORDS; i++) {
        passwords[i].username = NULL;
        passwords[i].password = NULL;
    }
}

int main() {
    init_passwords();

    // Example usage
    add_password("user1", "password1");
    add_password("user2", "password2");
    add_password("user3", "password3");

    // Test the password manager
    if (check_password("user1", "password2")) {
        printf("Success! Password found.\n");
    } else {
        printf("Oops! Password not found.\n");
    }

    // Reset the passwords
    reset_passwords();

    return 0;
}