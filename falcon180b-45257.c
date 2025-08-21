//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: artistic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int password_length;
    int uppercase_count = 0;
    int lowercase_count = 0;
    int digit_count = 0;
    int special_character_count = 0;

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    password_length = strlen(password);

    // Count uppercase characters
    for (int i = 0; i < password_length; i++) {
        if (isupper(password[i])) {
            uppercase_count++;
        }
    }

    // Count lowercase characters
    for (int i = 0; i < password_length; i++) {
        if (islower(password[i])) {
            lowercase_count++;
        }
    }

    // Count digits
    for (int i = 0; i < password_length; i++) {
        if (isdigit(password[i])) {
            digit_count++;
        }
    }

    // Count special characters
    for (int i = 0; i < password_length; i++) {
        if (!isalnum(password[i])) {
            special_character_count++;
        }
    }

    // Calculate password strength
    int strength = 0;
    if (password_length >= 8) {
        strength++;
    }
    if (uppercase_count > 0) {
        strength++;
    }
    if (lowercase_count > 0) {
        strength++;
    }
    if (digit_count > 0) {
        strength++;
    }
    if (special_character_count > 0) {
        strength++;
    }

    // Print password strength
    printf("Password strength: ");
    for (int i = 0; i < strength; i++) {
        printf("*");
    }
    printf("\n");

    return 0;
}