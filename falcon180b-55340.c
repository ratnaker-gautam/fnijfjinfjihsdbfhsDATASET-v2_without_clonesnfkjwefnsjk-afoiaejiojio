//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: lively
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

// Function to check if a given character is a letter or a number
int is_letter_or_number(char c) {
    return (isalpha(c) || isdigit(c));
}

// Function to check if a given password is strong enough
int is_password_strong(char* password) {
    int length = strlen(password);
    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_number = 0;
    int has_special_char = 0;

    // Check if the password has at least one uppercase letter
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            has_uppercase = 1;
            break;
        }
    }

    // Check if the password has at least one lowercase letter
    for (int i = 0; i < length; i++) {
        if (islower(password[i])) {
            has_lowercase = 1;
            break;
        }
    }

    // Check if the password has at least one number
    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            has_number = 1;
            break;
        }
    }

    // Check if the password has at least one special character
    for (int i = 0; i < length; i++) {
        if (!isalnum(password[i])) {
            has_special_char = 1;
            break;
        }
    }

    // If the password meets all the criteria, it is strong enough
    if (length >= 8 && has_uppercase && has_lowercase && has_number && has_special_char) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    char password[100];

    // Prompt the user to enter a password
    printf("Enter a password: ");
    fgets(password, sizeof(password), stdin);

    // Remove the newline character from the end of the password
    password[strcspn(password, "\n")] = '\0';

    // Check if the password is strong enough
    if (is_password_strong(password)) {
        printf("Password is strong enough.\n");
    } else {
        printf("Password is not strong enough.\n");
    }

    return 0;
}