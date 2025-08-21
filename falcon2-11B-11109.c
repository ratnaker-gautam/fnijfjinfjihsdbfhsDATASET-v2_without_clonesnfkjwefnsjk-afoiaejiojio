//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: puzzling
#include <stdio.h>
#include <stdbool.h>
#include <string.h>

// Define the minimum password length
#define MIN_PASSWORD_LENGTH 8

// Define the maximum password length
#define MAX_PASSWORD_LENGTH 20

// Define the minimum password strength
#define MIN_PASSWORD_STRENGTH 8

// Define the maximum password strength
#define MAX_PASSWORD_STRENGTH 100

// Define the password characters
#define PASSWORD_CHARS "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*()_+-=[]{}|;:,.<>?/~`"

// Function to check the password strength
bool checkPasswordStrength(char* password) {
    // Check the password length
    if (strlen(password) < MIN_PASSWORD_LENGTH || strlen(password) > MAX_PASSWORD_LENGTH) {
        return false;
    }

    // Check the password strength
    int strength = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (password[i] >= 'a' && password[i] <= 'z') {
            strength++;
        } else if (password[i] >= 'A' && password[i] <= 'Z') {
            strength++;
        } else if (password[i] >= '0' && password[i] <= '9') {
            strength++;
        } else {
            strength = 0;
            break;
        }
    }

    if (strength >= MIN_PASSWORD_STRENGTH && strength <= MAX_PASSWORD_STRENGTH) {
        return true;
    } else {
        return false;
    }
}

// Function to print the password strength
void printPasswordStrength(bool strength) {
    if (strength) {
        printf("Password is strong\n");
    } else {
        printf("Password is weak\n");
    }
}

int main() {
    // Read the password from the user
    char password[MAX_PASSWORD_LENGTH];
    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);

    // Check the password strength
    if (checkPasswordStrength(password)) {
        printPasswordStrength(true);
    } else {
        printPasswordStrength(false);
    }

    return 0;
}