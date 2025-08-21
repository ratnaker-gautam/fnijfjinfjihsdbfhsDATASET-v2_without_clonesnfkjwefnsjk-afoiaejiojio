//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pwd.h>

#define MAX_PASSWORD_LENGTH 50
#define MAX_USERNAME_LENGTH 50

// Structure to store user information
typedef struct {
    char username[MAX_USERNAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
} user_info;

// Array to store all user information
user_info users[10];

// Function to prompt user for input
void get_user_input(void) {
    int i;
    for (i = 0; i < 10; i++) {
        printf("Enter username: ");
        fgets(users[i].username, MAX_USERNAME_LENGTH, stdin);
        printf("Enter password: ");
        fgets(users[i].password, MAX_PASSWORD_LENGTH, stdin);
    }
}

// Function to print all user information
void print_users(void) {
    int i;
    for (i = 0; i < 10; i++) {
        printf("%d. %s %s\n", i + 1, users[i].username, users[i].password);
    }
}

// Function to check if password is correct
int check_password(char *password) {
    int i;
    for (i = 0; i < 10; i++) {
        if (strcmp(password, users[i].password) == 0) {
            return 1; // Password is correct
        }
    }
    return 0; // Password is incorrect
}

int main(void) {
    int i;

    // Prompt user for input
    get_user_input();

    // Print all user information
    print_users();

    // Check if password is correct
    char *password = "secret";
    if (check_password(password)) {
        printf("Password is correct!\n");
    } else {
        printf("Password is incorrect:\n");
    }

    return 0;
}