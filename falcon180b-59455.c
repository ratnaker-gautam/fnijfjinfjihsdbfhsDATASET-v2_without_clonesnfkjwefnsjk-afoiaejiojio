//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: standalone
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 100 // Maximum length of password allowed

// Function to check if the password is strong
int isStrong(char password[MAX_LENGTH]) {
    // Check if the password contains at least one uppercase letter
    if (!isupper(password[0])) {
        printf("Password must contain at least one uppercase letter.\n");
        return 0;
    }

    // Check if the password contains at least one lowercase letter
    if (!islower(password[0])) {
        printf("Password must contain at least one lowercase letter.\n");
        return 0;
    }

    // Check if the password contains at least one digit
    if (!isdigit(password[0])) {
        printf("Password must contain at least one digit.\n");
        return 0;
    }

    // Check if the password contains at least one special character
    if (!strpbrk(password, "!@#$%^&*()_+-=[]{}|;:,.<>/?\\")) {
        printf("Password must contain at least one special character.\n");
        return 0;
    }

    // Check if the password is long enough
    if (strlen(password) < 8) {
        printf("Password must be at least 8 characters long.\n");
        return 0;
    }

    return 1; // Password is strong
}

int main() {
    char password[MAX_LENGTH];

    // Prompt the user to enter a password
    printf("Enter a password: ");
    fgets(password, MAX_LENGTH, stdin);

    // Remove the newline character from the password
    password[strcspn(password, "\n")] = '\0';

    // Check if the password is strong
    if (isStrong(password)) {
        printf("Password is strong.\n");
    } else {
        printf("Password is weak.\n");
    }

    return 0;
}