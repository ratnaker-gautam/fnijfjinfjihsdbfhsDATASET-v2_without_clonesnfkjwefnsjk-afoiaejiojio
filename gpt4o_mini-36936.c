//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 12
#define NUM_PASSWORDS 5

// Function to generate a random secure password
void generatePassword(char *password) {
    const char *charset = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*()-_=+";
    int charsetSize = strlen(charset);
    
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        // Generate a random index for charset
        int index = rand() % charsetSize;
        password[i] = charset[index];
    }
    password[PASSWORD_LENGTH] = '\0'; // Null-terminate the password string
}

// Function to display the generated passwords
void displayPasswords(char passwords[NUM_PASSWORDS][PASSWORD_LENGTH + 1]) {
    printf("\nYour secure passwords are:\n");
    for (int i = 0; i < NUM_PASSWORDS; i++) {
        printf("Password %d: %s\n", i + 1, passwords[i]);
    }
}

int main() {
    // Seed the random number generator
    srand((unsigned int)time(NULL));
    
    // Array to hold generated passwords
    char passwords[NUM_PASSWORDS][PASSWORD_LENGTH + 1];

    // Generate the requested number of passwords
    for (int i = 0; i < NUM_PASSWORDS; i++) {
        generatePassword(passwords[i]);
    }
    
    // Display the generated passwords
    displayPasswords(passwords);
    
    // Add a retro-style menu for user interaction
    char choice;
    printf("\nWould you like to generate more passwords? (y/n) ");
    scanf(" %c", &choice);

    while (choice == 'y' || choice == 'Y') {
        for (int i = 0; i < NUM_PASSWORDS; i++) {
            generatePassword(passwords[i]);
        }
        displayPasswords(passwords);
        printf("\nWould you like to generate more passwords? (y/n) ");
        scanf(" %c", &choice);
    }

    printf("\nThank you for using the Secure Password Generator!\n");
    return 0;
}