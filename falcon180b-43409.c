//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: surprised
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_PASSWORD_LENGTH 100

// Function to check if a character is a letter or a digit
int is_valid_character(char c) {
    return isalnum(c);
}

// Function to check if a password contains at least one uppercase letter
int contains_uppercase(char *password) {
    int i;
    for (i = 0; i < strlen(password); i++) {
        if (isupper(password[i])) {
            return 1;
        }
    }
    return 0;
}

// Function to check if a password contains at least one lowercase letter
int contains_lowercase(char *password) {
    int i;
    for (i = 0; i < strlen(password); i++) {
        if (islower(password[i])) {
            return 1;
        }
    }
    return 0;
}

// Function to check if a password contains at least one digit
int contains_digit(char *password) {
    int i;
    for (i = 0; i < strlen(password); i++) {
        if (isdigit(password[i])) {
            return 1;
        }
    }
    return 0;
}

// Function to check if a password contains at least one special character
int contains_special_character(char *password) {
    int i;
    for (i = 0; i < strlen(password); i++) {
        if (!isalnum(password[i])) {
            return 1;
        }
    }
    return 0;
}

// Function to calculate the password strength
int calculate_password_strength(char *password) {
    int length = strlen(password);
    int uppercase = contains_uppercase(password);
    int lowercase = contains_lowercase(password);
    int digit = contains_digit(password);
    int special_character = contains_special_character(password);

    int strength = 0;

    if (length >= 8) {
        strength++;
    }

    if (uppercase) {
        strength++;
    }

    if (lowercase) {
        strength++;
    }

    if (digit) {
        strength++;
    }

    if (special_character) {
        strength++;
    }

    return strength;
}

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    int strength = calculate_password_strength(password);

    if (strength < 3) {
        printf("Weak password\n");
    } else if (strength < 5) {
        printf("Moderate password\n");
    } else {
        printf("Strong password\n");
    }

    return 0;
}