//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORD_LENGTH 20
#define MAX_USER_NAME_LENGTH 20

// Struct to store user information
struct user {
    char name[MAX_USER_NAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
};

// Function to prompt user for input
void get_user_input(struct user *user) {
    printf("Enter your name: ");
    fgets(user->name, MAX_USER_NAME_LENGTH, stdin);
    printf("Enter your password: ");
    fgets(user->password, MAX_PASSWORD_LENGTH, stdin);
}

// Function to print user information
void print_user_info(struct user *user) {
    printf("Hello, %s!\n", user->name);
    printf("Your password is: %s\n", user->password);
}

// Function to check if passwords match
int check_password(struct user *user, char *new_password) {
    int ret = 0;
    if (strcmp(user->password, new_password) == 0) {
        ret = 1;
    } else {
        ret = 0;
    }
    return ret;
}

int main() {
    struct user user;

    // Prompt user for input
    get_user_input(&user);

    // Print user information
    print_user_info(&user);

    // Ask user to enter new password
    char new_password[MAX_PASSWORD_LENGTH];
    printf("Enter a new password: ");
    fgets(new_password, MAX_PASSWORD_LENGTH, stdin);

    // Check if passwords match
    if (check_password(&user, new_password)) {
        printf("New password is correct!\n");
    } else {
        printf("New password is incorrect. Try again.\n");
    }

    return 0;
}