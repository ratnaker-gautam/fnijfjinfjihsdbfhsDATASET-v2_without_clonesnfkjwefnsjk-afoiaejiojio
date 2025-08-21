//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PASSWORD_MAX_LENGTH 20
#define MAX_USERS 10

// Structure to store user and password information
typedef struct {
    char name[50];
    char password[PASSWORD_MAX_LENGTH];
} user_info;

// Array to store user and password information
user_info users[MAX_USERS];

// Function to prompt user for input
void get_input(void) {
    printf("Enter your name: ");
    fgets(users[0].name, 50, stdin);
    printf("Enter your password: ");
    fgets(users[0].password, PASSWORD_MAX_LENGTH, stdin);
}

// Function to display the user and password information
void display_info(void) {
    printf("User Information:\n");
    printf("Name: %s\n", users[0].name);
    printf("Password: %s\n", users[0].password);
}

// Function to check if the password is correct
int check_password(const char *password) {
    int i = 0;
    while (users[i].password[i] != '\0') {
        if (users[i].password[i] != password[i]) {
            return 0;
        }
        i++;
    }
    return 1;
}

int main(void) {
    srand(time(NULL));

    // Initialize the user and password information
    for (int i = 0; i < MAX_USERS; i++) {
        users[i].name[0] = '\0';
        users[i].password[0] = '\0';
    }

    // Prompt user for input
    get_input();

    // Display the user and password information
    display_info();

    // Check if the password is correct
    if (check_password(users[0].password)) {
        printf("Password is correct! Welcome to the secure area.\n");
    } else {
        printf("Incorrect password. Try again.\n");
    }

    return 0;
}