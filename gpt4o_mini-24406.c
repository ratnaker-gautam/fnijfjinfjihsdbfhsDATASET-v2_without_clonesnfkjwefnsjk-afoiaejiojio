//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 12
#define NUM_PASSWORDS 5
#define CHARACTER_POOL "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*()_+"
#define POOL_SIZE (sizeof(CHARACTER_POOL) - 1)

// Function prototypes
void generate_password(char *password, int length);
void print_passwords(char passwords[NUM_PASSWORDS][PASSWORD_LENGTH + 1]);

// Main function to run the password generator
int main() {
    srand(time(NULL)); // Seed the random number generator
    printf("🎉 Welcome to the Energetic Password Generator! 🎉\n\n");

    char passwords[NUM_PASSWORDS][PASSWORD_LENGTH + 1]; // Array to store generated passwords

    // Generate multiple passwords
    for (int i = 0; i < NUM_PASSWORDS; i++) {
        generate_password(passwords[i], PASSWORD_LENGTH);
    }

    // Print the generated passwords
    print_passwords(passwords);
    printf("🚀 Happy Passwording! Remember to keep your passwords safe! 🚀\n");

    return 0;
}

// Function to generate a password
void generate_password(char *password, int length) {
    for (int i = 0; i < length; i++) {
        // Choose a random character from the character pool
        password[i] = CHARACTER_POOL[rand() % POOL_SIZE];
    }
    password[length] = '\0'; // Null-terminate the string
}

// Function to print the generated passwords
void print_passwords(char passwords[NUM_PASSWORDS][PASSWORD_LENGTH + 1]) {
    printf("📝 Here are your securely generated passwords:\n");
    for (int i = 0; i < NUM_PASSWORDS; i++) {
        printf("Password %d: %s\n", i + 1, passwords[i]);
    }
}

// Function to clear the password array (for security)
void clear_passwords(char passwords[NUM_PASSWORDS][PASSWORD_LENGTH + 1]) {
    for (int i = 0; i < NUM_PASSWORDS; i++) {
        memset(passwords[i], 0, PASSWORD_LENGTH + 1); // Clear password
    }
}