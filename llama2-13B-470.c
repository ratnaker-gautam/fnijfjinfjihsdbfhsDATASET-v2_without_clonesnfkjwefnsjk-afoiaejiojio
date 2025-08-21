//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PASSWORD_MAX_LENGTH 20
#define MAX_USERS 10

// Structure to store user information
struct user {
    char name[50];
    char password[PASSWORD_MAX_LENGTH];
};

// Array to store user information
struct user users[MAX_USERS];

// Function to prompt user for input
void get_input(struct user *user) {
    printf("Enter your name: ");
    fgets(user->name, 50, stdin);
    printf("Enter your password: ");
    fgets(user->password, PASSWORD_MAX_LENGTH, stdin);
}

// Function to print the password
void print_password(struct user *user) {
    printf("Password: %s\n", user->password);
}

// Function to check if the password is correct
int check_password(struct user *user, char *password) {
    if (strcmp(user->password, password) == 0) {
        return 1;
    } else {
        return 0;
    }
}

// Function to main program
int main() {
    int i;
    for (i = 0; i < MAX_USERS; i++) {
        struct user user;
        get_input(&user);
        users[i] = user;
    }

    char password[PASSWORD_MAX_LENGTH];
    int correct = 0;

    do {
        printf("Enter the username: ");
        char username[50];
        fgets(username, 50, stdin);

        for (i = 0; i < MAX_USERS; i++) {
            if (strcmp(username, users[i].name) == 0) {
                print_password(&users[i]);
                if (check_password(&users[i], password)) {
                    correct++;
                }
                break;
            }
        }

        if (i == MAX_USERS) {
            printf("Invalid username or password\n");
        }

    } while (correct < 1);

    return 0;
}