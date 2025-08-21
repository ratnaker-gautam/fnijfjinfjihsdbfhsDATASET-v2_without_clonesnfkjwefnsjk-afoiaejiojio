//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: systematic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PASSWORD_LENGTH 20
#define MAX_USERNAME_LENGTH 20

// Structure to store user information
typedef struct {
    char username[MAX_USERNAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
} user_info;

// Function to read and store user information
void read_user_info(user_info *user) {
    printf("Enter your username: ");
    fgets(user->username, MAX_USERNAME_LENGTH, stdin);
    printf("Enter your password: ");
    fgets(user->password, MAX_PASSWORD_LENGTH, stdin);
}

// Function to check if the user's password is correct
int check_password(const char *username, const char *password) {
    // Check if the username and password are valid
    if (strlen(username) < 1 || strlen(password) < 1) {
        return 0;
    }

    // Check if the username and password match
    if (strcmp(username, password) != 0) {
        return 0;
    }

    return 1;
}

int main() {
    user_info user;

    // Prompt the user to enter their information
    printf("Welcome to the password management system!\n");
    printf("Enter your username: ");
    read_user_info(&user);

    // Prompt the user to enter their password
    printf("Enter your password: ");
    read_user_info(&user);

    // Check if the user's password is correct
    if (check_password(user.username, user.password) == 0) {
        printf("Incorrect password. Try again!\n");
    } else {
        printf("Correct password. Welcome, %s!\n", user.username);
    }

    return 0;
}