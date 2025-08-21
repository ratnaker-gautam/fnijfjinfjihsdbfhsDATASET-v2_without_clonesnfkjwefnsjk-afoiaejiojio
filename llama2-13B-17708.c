//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: peaceful
// A peaceful password management program, inspired by nature's beauty

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PASSWORD_LENGTH 20
#define MAX_USERS 10

// Define a struct to store user information
struct user {
    char name[50];
    char password[PASSWORD_LENGTH];
};

// Define an array to store all users
struct user users[MAX_USERS];

// Function to generate a random password
void generate_password() {
    char password[PASSWORD_LENGTH];
    int i;
    for (i = 0; i < PASSWORD_LENGTH; i++) {
        password[i] = 'a' + (rand() % 26);
    }
    printf("Generated password: %s\n", password);
}

// Function to add a new user
void add_user(char *name, char *password) {
    int i;
    for (i = 0; i < MAX_USERS; i++) {
        if (strcmp(users[i].name, name) != 0) {
            break;
        }
    }
    if (i == MAX_USERS) {
        printf("User already exists\n");
        return;
    }
    strcpy(users[i].name, name);
    strcpy(users[i].password, password);
    printf("New user added: %s\n", name);
}

// Function to retrieve a user's password
char *get_password(int index) {
    if (index < 0 || index >= MAX_USERS) {
        printf("Invalid index\n");
        return NULL;
    }
    return users[index].password;
}

// Function to change a user's password
void change_password(int index, char *new_password) {
    if (index < 0 || index >= MAX_USERS) {
        printf("Invalid index\n");
        return;
    }
    strcpy(users[index].password, new_password);
    printf("Password changed for %s\n", users[index].name);
}

// Function to check if a user's password is correct
int check_password(int index, char *password) {
    if (index < 0 || index >= MAX_USERS) {
        printf("Invalid index\n");
        return 0;
    }
    if (strcmp(users[index].password, password) == 0) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    // Add some users
    add_user("Alice", "password1");
    add_user("Bob", "password2");
    add_user("Charlie", "password3");

    // Retrieve a user's password
    char *password = get_password(0);
    printf("Retrieved password for Alice: %s\n", password);

    // Change a user's password
    change_password(0, "new_password4");

    // Check if a user's password is correct
    int correct = check_password(0, "password4");
    if (correct) {
        printf("Password is correct for Alice\n");
    } else {
        printf("Password is incorrect for Alice\n");
    }

    return 0;
}