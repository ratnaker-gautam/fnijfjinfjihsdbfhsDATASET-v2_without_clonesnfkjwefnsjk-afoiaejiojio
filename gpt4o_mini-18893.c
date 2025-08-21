//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 12
#define CHARSET "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*()_-+=<>?{}[]|"
#define CHARSET_SIZE (sizeof(CHARSET) - 1)

void generatePassword(char *password, int length) {
    // Seed the random number generator
    srand(time(NULL));
    
    for (int i = 0; i < length; i++) {
        // Randomly choose a character from CHARSET
        password[i] = CHARSET[rand() % CHARSET_SIZE];
    }
    // Null-terminate the password string
    password[length] = '\0';
}

void displayPassword(const char *password) {
    printf("Generated Password: %s\n", password);
}

int main() {
    // Setting up the password array and its length
    char password[PASSWORD_LENGTH + 1]; // +1 for the null terminator

    printf("Welcome to the Secure Password Generator!\n");
    printf("Generating a secure password of length %d...\n", PASSWORD_LENGTH);

    // Generate and display the password using the defined function
    generatePassword(password, PASSWORD_LENGTH);
    displayPassword(password);

    // Prompt user to create another password if desired
    char choice;
    do {
        printf("Would you like to generate another password? (y/n): ");
        while ((choice = getchar()) != '\n' && choice != EOF); // Clear the input buffer
        choice = getchar(); // Get the user input for their choice

        if (choice == 'y' || choice == 'Y') {
            generatePassword(password, PASSWORD_LENGTH);
            displayPassword(password);
        } else if (choice != 'n' && choice != 'N') {
            printf("Invalid choice. Please enter 'y' or 'n'.\n");
        }

        // Clear the input buffer after each iteration
        while ((getchar()) != '\n' && choice != EOF);
    } while (choice == 'y' || choice == 'Y');

    printf("Thank you for using the Secure Password Generator! Stay secure!\n");
    return 0;
}