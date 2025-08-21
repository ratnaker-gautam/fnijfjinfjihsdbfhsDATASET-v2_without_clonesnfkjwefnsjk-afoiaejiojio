//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: visionary
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PASSWORDS 10
#define MAX_ATTEMPTS 3

struct password {
    char *username;
    char *password;
    int attempts;
};

typedef struct password password_t;

password_t passwords[MAX_PASSWORDS];
int current_password = 0;

void add_password(char *username, char *password) {
    passwords[current_password].username = username;
    passwords[current_password].password = password;
    passwords[current_password].attempts = 0;
    current_password++;
}

int verify_password(char *username, char *password) {
    int i = 0;
    for (i = 0; i < current_password; i++) {
        if (strcmp(passwords[i].username, username) == 0 && strcmp(passwords[i].password, password) == 0) {
            passwords[i].attempts++;
            if (passwords[i].attempts >= MAX_ATTEMPTS) {
                passwords[i].attempts = 0;
                return 1;
            }
            return 0;
        }
    }
    return -1;
}

void reset_password(char *username) {
    int i = 0;
    for (i = 0; i < current_password; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            passwords[i].attempts = 0;
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    add_password("user1", "password1");
    add_password("user2", "password2");
    add_password("user3", "password3");

    while (1) {
        printf("Enter username: ");
        char username[50];
        fgets(username, 50, stdin);
        printf("Enter password: ");
        char password[50];
        fgets(password, 50, stdin);

        if (verify_password(username, password) == 1) {
            printf("Access granted!\n");
        } else {
            printf("Incorrect password. Try again...\n");
            reset_password(username);
        }
    }

    return 0;
}