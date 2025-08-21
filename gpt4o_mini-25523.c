//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 12
#define NUM_PASSWORDS 5

// Function declarations
void generate_password(char *password);
int contains_uppercase(const char *password);
int contains_lowercase(const char *password);
int contains_digit(const char *password);
int contains_special(const char *password);
void display_passwords(char passwords[NUM_PASSWORDS][PASSWORD_LENGTH + 1]);

// Character sets for password generation
const char uppercase[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const char lowercase[] = "abcdefghijklmnopqrstuvwxyz";
const char digits[] = "0123456789";
const char special[] = "!@#$%^&*()-_=+[]{}|;:,.<>?/`~";

int main() {
    char passwords[NUM_PASSWORDS][PASSWORD_LENGTH + 1];
    
    // Seed the random number generator
    srand((unsigned int)time(NULL));

    // Generate multiple passwords
    for (int i = 0; i < NUM_PASSWORDS; i++) {
        generate_password(passwords[i]);
    }

    // Display generated passwords
    display_passwords(passwords);
    
    return 0;
}

// Function to generate a secure password
void generate_password(char *password) {
    int index = 0;
    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;
    
    while (index < PASSWORD_LENGTH) {
        int random_type = rand() % 4;

        switch (random_type) {
            case 0:
                password[index++] = uppercase[rand() % strlen(uppercase)];
                has_upper = 1;
                break;
            case 1:
                password[index++] = lowercase[rand() % strlen(lowercase)];
                has_lower = 1;
                break;
            case 2:
                password[index++] = digits[rand() % strlen(digits)];
                has_digit = 1;
                break;
            case 3:
                password[index++] = special[rand() % strlen(special)];
                has_special = 1;
                break;
        }
    }

    // Make sure all conditions are met
    if (!has_upper || !has_lower || !has_digit || !has_special) {
        generate_password(password);
    }

    password[PASSWORD_LENGTH] = '\0'; // Null-terminate the string
}

// Function to display passwords
void display_passwords(char passwords[NUM_PASSWORDS][PASSWORD_LENGTH + 1]) {
    printf("Generated Secure Passwords:\n");
    for (int i = 0; i < NUM_PASSWORDS; i++) {
        printf("%d: %s\n", i + 1, passwords[i]);
    }
}

// Utility functions to ensure password criteria are met
int contains_uppercase(const char *password) {
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        if (password[i] >= 'A' && password[i] <= 'Z') {
            return 1;
        }
    }
    return 0;
}

int contains_lowercase(const char *password) {
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        if (password[i] >= 'a' && password[i] <= 'z') {
            return 1;
        }
    }
    return 0;
}

int contains_digit(const char *password) {
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        if (password[i] >= '0' && password[i] <= '9') {
            return 1;
        }
    }
    return 0;
}

int contains_special(const char *password) {
    const char *special_chars = "!@#$%^&*()-_=+[]{}|;:,.<>?/`~";
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        if (strchr(special_chars, password[i])) {
            return 1;
        }
    }
    return 0;
}