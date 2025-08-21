//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PASSWORD_MAX_LENGTH 30
#define USER_NAME_MAX_LENGTH 20

// Structure to store user information
typedef struct {
    char username[USER_NAME_MAX_LENGTH];
    char password[PASSWORD_MAX_LENGTH];
} user_info;

// Array to store all user information
user_info users[10];

// Function to get user input for username and password
void get_user_input(user_info *user) {
    printf("Enter your username: ");
    fgets(user->username, USER_NAME_MAX_LENGTH, stdin);
    printf("Enter your password: ");
    fgets(user->password, PASSWORD_MAX_LENGTH, stdin);
}

// Function to check if the password is correct
int check_password(user_info *user) {
    int correct = 0;
    printf("Your password is: %s\n", user->password);
    if (strcmp(user->password, "happy password") == 0) {
        correct = 1;
    }
    return correct;
}

// Function to store user information in the array
void store_user(user_info *user) {
    int i;
    for (i = 0; i < 10; i++) {
        if (strcmp(users[i].username, user->username) == 0) {
            break;
        }
    }
    if (i == 10) {
        printf("Sorry, the maximum number of users has been reached! :(");
        return;
    }
    users[i] = *user;
}

// Function to display the stored user information
void display_users() {
    int i;
    for (i = 0; i < 10; i++) {
        printf("%d. %s (%s)\n", i + 1, users[i].username, users[i].password);
    }
}

int main() {
    // Initialize the array with default values
    for (int i = 0; i < 10; i++) {
        users[i].username[0] = '\0';
        users[i].password[0] = '\0';
    }

    // Ask the user for their username and password
    user_info user;
    get_user_input(&user);

    // Check if the password is correct
    int correct = check_password(&user);
    if (correct == 0) {
        printf("Sorry, your password is incorrect! :(");
        return 1;
    }

    // Store the user information in the array
    store_user(&user);

    // Display the stored user information
    display_users();

    return 0;
}