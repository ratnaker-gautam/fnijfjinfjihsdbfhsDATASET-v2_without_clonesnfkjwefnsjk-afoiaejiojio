//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Function to check if the password contains at least one uppercase letter
int has_uppercase(char* password) {
    int i = 0;
    while (password[i]) {
        if (isupper(password[i])) {
            return 1;
        }
        i++;
    }
    return 0;
}

// Function to check if the password contains at least one lowercase letter
int has_lowercase(char* password) {
    int i = 0;
    while (password[i]) {
        if (islower(password[i])) {
            return 1;
        }
        i++;
    }
    return 0;
}

// Function to check if the password contains at least one digit
int has_digit(char* password) {
    int i = 0;
    while (password[i]) {
        if (isdigit(password[i])) {
            return 1;
        }
        i++;
    }
    return 0;
}

// Function to check if the password contains at least one special character
int has_special_char(char* password) {
    int i = 0;
    while (password[i]) {
        if (!isalnum(password[i])) {
            return 1;
        }
        i++;
    }
    return 0;
}

// Function to check the strength of the password
int check_password_strength(char* password) {
    int strength = 0;

    // Check for uppercase letter
    if (has_uppercase(password)) {
        strength++;
    }

    // Check for lowercase letter
    if (has_lowercase(password)) {
        strength++;
    }

    // Check for digit
    if (has_digit(password)) {
        strength++;
    }

    // Check for special character
    if (has_special_char(password)) {
        strength++;
    }

    if (strength == 0) {
        printf("Thy password is as weak as a newborn lamb.\n");
    } else if (strength == 1) {
        printf("Thy password hath some strength, but still needs improvement.\n");
    } else if (strength == 2) {
        printf("Thy password is of moderate strength.\n");
    } else if (strength == 3) {
        printf("Thy password is strong and shall protect thy secrets well.\n");
    } else if (strength == 4) {
        printf("Verily, thy password is a fortress that none shall breach!\n");
    }

    return strength;
}

int main() {
    char password[MAX_LENGTH];
    printf("Enter thy password: ");
    fgets(password, MAX_LENGTH, stdin);
    password[strcspn(password, "\n")] = '\0';

    int strength = check_password_strength(password);

    return 0;
}