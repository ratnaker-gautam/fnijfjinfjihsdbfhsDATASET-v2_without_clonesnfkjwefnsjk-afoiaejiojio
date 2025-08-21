//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: medieval
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PASSWORDS 10
#define MAX_USERS 10

// Structure to store user and password information
struct user_password {
    char name[50];
    char password[50];
};

// Function to prompt user for input
void get_input(struct user_password *user) {
    printf("Welcome, fair knight! What is thy name? ");
    fgets(user->name, 50, stdin);
    printf("And what is thy password? ");
    fgets(user->password, 50, stdin);
}

// Function to display the list of users and their passwords
void display_users(struct user_password users[]) {
    int i;
    for (i = 0; i < MAX_USERS; i++) {
        if (users[i].name[0] != '\0') {
            printf("User: %s\nPassword: %s\n", users[i].name, users[i].password);
        }
    }
}

// Function to check if a user's password is correct
int check_password(struct user_password user, char *correct_password) {
    int result = 0;
    if (strcmp(user.password, correct_password) == 0) {
        result = 1;
    }
    return result;
}

int main() {
    struct user_password users[MAX_USERS];
    int i;

    // Prompt user for input
    for (i = 0; i < MAX_USERS; i++) {
        get_input(&users[i]);
    }

    // Display the list of users and their passwords
    display_users(users);

    // Loop until user quits
    while (1) {
        // Prompt user for input
        for (i = 0; i < MAX_USERS; i++) {
            get_input(&users[i]);
        }

        // Check if user wants to quit
        if (users[0].name[0] == '\0') {
            break;
        }

        // Display the list of users and their passwords
        display_users(users);
    }

    return 0;
}