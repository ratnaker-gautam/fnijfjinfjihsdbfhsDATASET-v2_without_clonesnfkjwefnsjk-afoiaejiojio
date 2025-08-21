//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PASSWORDS 10
#define MAX_ATTEMPTS 3

struct password {
    char *name;
    char *password;
};

int main() {
    struct password passwords[MAX_PASSWORDS];
    int i, attempts = 0;

    // Initialize passwords
    for (i = 0; i < MAX_PASSWORDS; i++) {
        passwords[i].name = "User";
        passwords[i].password = "password123";
    }

    // Password management loop
    while (1) {
        // Display login prompt
        printf("Welcome to the password management system!\n");

        // Get user input
        char user_input[100];
        fgets(user_input, 100, stdin);

        // Check if user input is valid
        if (strcmp(user_input, "login") == 0) {
            // Login successful, proceed to main menu
            printf("Welcome, %s!\n", passwords[0].name);
            break;
        } else if (strcmp(user_input, "register") == 0) {
            // Register new user
            char new_password[100];
            printf("Enter new password: ");
            fgets(new_password, 100, stdin);
            passwords[0].password = new_password;
            break;
        } else {
            // Incorrect input, display error message
            printf("Invalid input. Please enter 'login' or 'register'.\n");
            attempts++;
            if (attempts >= MAX_ATTEMPTS) {
                printf("Too many invalid input attempts. System shutting down...\n");
                exit(1);
            }
        }
    }

    // Main menu loop
    while (1) {
        // Display menu options
        printf("Available options:\n");
        printf(" 1. View passwords\n");
        printf(" 2. Change password\n");
        printf(" 3. Logout\n");

        // Get user input
        char user_input[100];
        fgets(user_input, 100, stdin);

        // Check if user input is valid
        if (strcmp(user_input, "1") == 0) {
            // View passwords
            printf("Passwords:\n");
            for (i = 0; i < MAX_PASSWORDS; i++) {
                printf("  %d. %s (%s)\n", i + 1, passwords[i].name, passwords[i].password);
            }
        } else if (strcmp(user_input, "2") == 0) {
            // Change password
            int password_index = 0;
            char new_password[100];
            printf("Enter new password: ");
            fgets(new_password, 100, stdin);
            passwords[password_index].password = new_password;
            printf("Password updated successfully!\n");
        } else if (strcmp(user_input, "3") == 0) {
            // Logout
            printf("Logging out...\n");
            exit(0);
        } else {
            // Incorrect input, display error message
            printf("Invalid input. Please enter a valid option.\n");
        }
    }

    return 0;
}