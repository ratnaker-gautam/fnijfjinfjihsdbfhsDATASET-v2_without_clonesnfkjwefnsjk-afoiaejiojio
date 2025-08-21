//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: invasive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_PASSWORDS 10
#define MAX_ATTEMPTS 3

// Structure to store password and attempt count
typedef struct {
    char *password;
    int attempts;
} password_t;

// Global variables to store passwords and attempt counts
password_t passwords[MAX_PASSWORDS];
int attempts[MAX_PASSWORDS];

// Function to prompt user for password and check if correct
void check_password(void) {
    int i = 0;
    char password[100];

    // Prompt user for password
    printf("Enter your password: ");

    // Read password from user
    fgets(password, 100, stdin);

    // Check if password is correct
    for (i = 0; i < MAX_PASSWORDS; i++) {
        if (strcmp(password, passwords[i].password) == 0) {
            // Password is correct, decrement attempt count
            passwords[i].attempts--;
            break;
        }
    }

    // If password is not found, increment attempt count
    if (i == MAX_PASSWORDS) {
        passwords[i].attempts++;
    }
}

// Function to display password and attempt count
void display_password(void) {
    int i = 0;

    // Display password and attempt count for each password
    for (i = 0; i < MAX_PASSWORDS; i++) {
        printf("%d. %s (%d attempts)\n", i + 1, passwords[i].password, attempts[i]);
    }
}

// Function to main program
int main(void) {
    // Initialize passwords and attempt counts
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        passwords[i].password = NULL;
        attempts[i] = MAX_ATTEMPTS;
    }

    // Main program loop
    while (1) {
        // Display password and attempt count
        display_password();

        // Check if user wants to quit
        if (getchar() == 'q') {
            break;
        }

        // Prompt user for password and check if correct
        check_password();
    }

    return 0;
}