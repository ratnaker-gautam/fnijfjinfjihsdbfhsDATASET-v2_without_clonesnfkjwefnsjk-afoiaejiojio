//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 12  // Default password length
#define NUM_PASSWORDS 5     // Number of passwords to generate

// Function to generate a random character set
void generate_random_charset(char *charset) {
    char *lowercase = "abcdefghijklmnopqrstuvwxyz";
    char *uppercase = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    char *digits = "0123456789";
    char *special_chars = "!@#$%^&*()_+[]{}|;:,.<>?";

    // Combine character sets into one
    strcpy(charset, lowercase);
    strcat(charset, uppercase);
    strcat(charset, digits);
    strcat(charset, special_chars);
}

// Function to generate a single password
void generate_password(char *password, const char *charset, int length) {
    int charset_length = strlen(charset);
    for (int i = 0; i < length; i++) {
        password[i] = charset[rand() % charset_length];
    }
    password[length] = '\0'; // Null-terminate the string
}

// Function to ensure we are generating unique passwords
int is_unique(char passwords[][PASSWORD_LENGTH + 1], int count, const char *new_password) {
    for (int i = 0; i < count; i++) {
        if (strcmp(passwords[i], new_password) == 0) {
            return 0; // Not unique
        }
    }
    return 1; // Unique
}

int main() {
    srand(time(0)); // Seed the random number generator

    char charset[256]; // Array to hold the complete character set
    generate_random_charset(charset); // Populate the character set

    char passwords[NUM_PASSWORDS][PASSWORD_LENGTH + 1]; // Array to hold the generated passwords
    int count = 0; // Count of generated passwords

    // Generate passwords
    while (count < NUM_PASSWORDS) {
        char new_password[PASSWORD_LENGTH + 1];
        generate_password(new_password, charset, PASSWORD_LENGTH);

        // Check for uniqueness before storing
        if (is_unique(passwords, count, new_password)) {
            strcpy(passwords[count], new_password);
            count++;
        }
    }

    // Display the generated passwords
    printf("Generated Passwords:\n");
    for (int i = 0; i < NUM_PASSWORDS; i++) {
        printf("%d: %s\n", i + 1, passwords[i]);
    }

    return 0;
}