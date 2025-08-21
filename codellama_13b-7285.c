//Code Llama-13B DATASET v1.0 Category: Password management ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store user information
struct User {
    char username[32];
    char password[32];
};

// Function to get user input
void get_user_input(struct User *user) {
    printf("Enter your username: ");
    scanf("%31s", user->username);
    printf("Enter your password: ");
    scanf("%31s", user->password);
}

// Function to check if user exists
int user_exists(struct User *users, int num_users, char *username) {
    for (int i = 0; i < num_users; i++) {
        if (strcmp(users[i].username, username) == 0) {
            return 1;
        }
    }
    return 0;
}

// Function to add a new user
void add_user(struct User *users, int *num_users) {
    struct User user;
    get_user_input(&user);
    if (user_exists(users, *num_users, user.username)) {
        printf("User already exists!\n");
        return;
    }
    users[*num_users] = user;
    (*num_users)++;
}

// Function to check if password is correct
int check_password(struct User *user, char *password) {
    return strcmp(user->password, password) == 0;
}

// Main function
int main() {
    struct User users[10];
    int num_users = 0;
    char username[32];
    char password[32];

    // Add users
    add_user(users, &num_users);
    add_user(users, &num_users);
    add_user(users, &num_users);

    // Check if user exists
    printf("Enter your username: ");
    scanf("%31s", username);
    if (user_exists(users, num_users, username)) {
        printf("Enter your password: ");
        scanf("%31s", password);
        if (check_password(&users[0], password)) {
            printf("Access granted!\n");
        } else {
            printf("Access denied!\n");
        }
    } else {
        printf("User not found!\n");
    }

    return 0;
}