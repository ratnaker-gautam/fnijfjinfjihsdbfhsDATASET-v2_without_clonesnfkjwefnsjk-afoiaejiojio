//Code Llama-13B DATASET v1.0 Category: Password Strength Checker ; Style: inquisitive
// C Password Strength Checker
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to check password strength
int check_password_strength(char *password) {
    // Define variables
    int length = strlen(password);
    int uppercase = 0, lowercase = 0, number = 0, special = 0;
    char c;

    // Check length
    if (length < 8) {
        return 0;
    }

    // Check uppercase, lowercase, number, and special characters
    for (int i = 0; i < length; i++) {
        c = password[i];
        if (c >= 'A' && c <= 'Z') {
            uppercase++;
        } else if (c >= 'a' && c <= 'z') {
            lowercase++;
        } else if (c >= '0' && c <= '9') {
            number++;
        } else {
            special++;
        }
    }

    // Check if password contains at least one uppercase, one lowercase, one number, and one special character
    if (uppercase == 0 || lowercase == 0 || number == 0 || special == 0) {
        return 0;
    }

    // Check if password contains at least two uppercase, two lowercase, two numbers, and two special characters
    if (uppercase < 2 || lowercase < 2 || number < 2 || special < 2) {
        return 0;
    }

    // Return 1 if password is strong
    return 1;
}

// Main function
int main() {
    // Define variables
    char password[100];
    int strength;

    // Get password from user
    printf("Enter password: ");
    fgets(password, 100, stdin);

    // Check password strength
    strength = check_password_strength(password);

    // Print password strength
    if (strength == 0) {
        printf("Password is weak!\n");
    } else {
        printf("Password is strong!\n");
    }

    // Exit program
    return 0;
}