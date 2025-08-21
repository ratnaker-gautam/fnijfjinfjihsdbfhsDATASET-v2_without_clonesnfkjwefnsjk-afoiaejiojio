//GPT-4o-mini DATASET v1.0 Category: Secure Password Generator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PASSWORD_LENGTH 16
#define NUM_SPECIAL_CHARACTERS 10
#define NUM_DIGITS 10
#define NUM_ALPHA_UPPER 26
#define NUM_ALPHA_LOWER 26

// Function to generate a random password
void generate_password(char *password) {
    // Define character sets to choose from
    const char special_characters[NUM_SPECIAL_CHARACTERS] = {'!', '@', '#', '$', '%', '^', '&', '*', '(', ')'};
    const char digits[NUM_DIGITS] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9'};
    const char alpha_lower[NUM_ALPHA_LOWER] = "abcdefghijklmnopqrstuvwxyz";
    const char alpha_upper[NUM_ALPHA_UPPER] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

    // Seeding random number generator
    srand(time(NULL));

    // Randomly choosing characters from different sets
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        int category = rand() % 4;
        switch (category) {
            case 0:
                password[i] = special_characters[rand() % NUM_SPECIAL_CHARACTERS];
                break;
            case 1:
                password[i] = digits[rand() % NUM_DIGITS];
                break;
            case 2:
                password[i] = alpha_lower[rand() % NUM_ALPHA_LOWER];
                break;
            case 3:
                password[i] = alpha_upper[rand() % NUM_ALPHA_UPPER];
                break;
            default:
                break; // Should never be reached
        }
    }
    password[PASSWORD_LENGTH] = '\0'; // Null-terminate the password string
}

// Function to print a password
void print_password(const char *password) {
    printf("Generated Password: %s\n", password);
}

// Function to check password strength
int check_password_strength(const char *password) {
    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;

    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        if (password[i] >= 'A' && password[i] <= 'Z') {
            has_upper = 1;
        } else if (password[i] >= 'a' && password[i] <= 'z') {
            has_lower = 1;
        } else if (password[i] >= '0' && password[i] <= '9') {
            has_digit = 1;
        } else {
            has_special = 1;
        }
    }

    // Return strength value
    return has_upper && has_lower && has_digit && has_special;
}

int main() {
    // Array to store generated password
    char password[PASSWORD_LENGTH + 1];

    printf("Secure Password Generator\n");
    printf("=========================\n");

    // Loop to generate multiple passwords
    for (int count = 0; count < 5; count++) {
        generate_password(password);
        print_password(password);

        if (check_password_strength(password)) {
            printf("Password Strength: Strong\n\n");
        } else {
            printf("Password Strength: Weak\n\n");
        }
    }

    return 0;
}