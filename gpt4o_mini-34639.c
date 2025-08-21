//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PASSWORD_LENGTH 12
#define NUM_PASSWORDS 5

// Function to generate a random character
char generate_random_char() {
    int random_choice = rand() % 3; // 0: lower, 1: upper, 2: digit/special
    if (random_choice == 0) {
        // Lowercase letters
        return 'a' + (rand() % 26);
    } else if (random_choice == 1) {
        // Uppercase letters
        return 'A' + (rand() % 26);
    } else {
        // Digits and special characters
        char special[] = "!@#$%^&*()_+";
        return (rand() % 10) ? ('0' + (rand() % 10)) : special[rand() % strlen(special)];
    }
}

// Function to generate a secure password
void generate_password(char *password, int length) {
    for (int i = 0; i < length; i++) {
        password[i] = generate_random_char();
    }
    password[length] = '\0'; // Null-terminate the string
}

// Function to display generated passwords
void display_passwords(char passwords[][PASSWORD_LENGTH + 1], int count) {
    printf("\nGenerated Passwords:\n");
    for (int i = 0; i < count; i++) {
        printf("%d: %s\n", i + 1, passwords[i]);
    }
}

// Main function
int main() {
    // Seed random number generator for different results
    srand(time(NULL));

    // Array to hold generated passwords
    char passwords[NUM_PASSWORDS][PASSWORD_LENGTH + 1];

    // Generate passwords
    for (int i = 0; i < NUM_PASSWORDS; i++) {
        generate_password(passwords[i], PASSWORD_LENGTH);
    }

    // Display generated passwords
    display_passwords(passwords, NUM_PASSWORDS);
    
    return 0;
}