//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PASSWORDS 10
#define MAX_ATTEMPTS 3

// Structure to store password information
typedef struct {
    char *username;
    char *password;
    int attempts;
} user_info;

// Function to generate a random password
void generate_password(char *password) {
    int i, j;
    for (i = 0; i < 10; i++) {
        password[i] = 'a' + (rand() % 26);
    }
}

// Function to check if the password is correct
int check_password(char *password, char *expected) {
    int i, j;
    for (i = 0; i < strlen(expected); i++) {
        if (password[i] != expected[i]) {
            return 0;
        }
    }
    return 1;
}

// Function to login to the system
int login(user_info *user) {
    char password[10];
    generate_password(password);
    if (check_password(password, user->password)) {
        printf("Welcome, %s!\n", user->username);
        return 1;
    } else {
        user->attempts++;
        if (user->attempts >= MAX_ATTEMPTS) {
            printf("Too many attempts! You have been locked out.\n");
            return 0;
        }
        printf("Incorrect password. Try again...\n");
        return 0;
    }
}

int main() {
    user_info users[] = {
        {"Alice", "password1", 0},
        {"Bob", "password2", 0},
        {"Charlie", "password3", 0}
    };
    int i;
    for (i = 0; i < sizeof(users) / sizeof(users[0]); i++) {
        if (login(users + i)) {
            break;
        }
    }
    return 0;
}