//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: Alan Turing
#include <stdio.h>
#include <ctype.h>
#include <string.h>

// Function to check the strength of a password
int check_password_strength(char* password) {
    // Check the length of the password
    if (strlen(password) < 8) {
        return 0; // Weak password
    }

    // Check for uppercase letters
    if (strchr("ABCDEFGHIJKLMNOPQRSTUVWXYZ", toupper(password[0])) == NULL) {
        return 0; // Weak password
    }

    // Check for lowercase letters
    if (strchr("abcdefghijklmnopqrstuvwxyz", toupper(password[0])) == NULL) {
        return 0; // Weak password
    }

    // Check for digits
    if (strchr("0123456789", password[0]) == NULL) {
        return 0; // Weak password
    }

    // Check for special characters
    if (strchr("!@#$%^&*()-+", password[0]) == NULL) {
        return 0; // Weak password
    }

    // Check for at least one special character
    if (strchr("!@#$%^&*()-+", password[0]) == NULL) {
        return 0; // Weak password
    }

    // Check for at least one digit
    if (strchr("0123456789", password[0]) == NULL) {
        return 0; // Weak password
    }

    // Check for at least one uppercase letter
    if (strchr("ABCDEFGHIJKLMNOPQRSTUVWXYZ", toupper(password[0])) == NULL) {
        return 0; // Weak password
    }

    // Check for at least one lowercase letter
    if (strchr("abcdefghijklmnopqrstuvwxyz", toupper(password[0])) == NULL) {
        return 0; // Weak password
    }

    // Check for at least one non-alphanumeric character
    if (strchr("!@#$%^&*()-+", password[0]) == NULL) {
        return 0; // Weak password
    }

    return 1; // Strong password
}

int main() {
    // Prompt the user for a password
    char password[100];
    printf("Enter a password: ");
    fgets(password, sizeof(password), stdin);

    // Check the strength of the password
    int strength = check_password_strength(password);

    // Print the result
    if (strength == 0) {
        printf("Weak password.\n");
    } else {
        printf("Strong password.\n");
    }

    return 0;
}