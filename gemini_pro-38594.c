//GEMINI-pro DATASET v1.0 Category: Password Strength Checker ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to check if the password is strong
int check_password_strength(char *password) {
    // Check if the password is at least 8 characters long
    if (strlen(password) < 8) {
        return 0;
    }

    // Check if the password contains at least one uppercase letter
    int has_uppercase = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (password[i] >= 'A' && password[i] <= 'Z') {
            has_uppercase = 1;
            break;
        }
    }
    if (!has_uppercase) {
        return 0;
    }

    // Check if the password contains at least one lowercase letter
    int has_lowercase = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (password[i] >= 'a' && password[i] <= 'z') {
            has_lowercase = 1;
            break;
        }
    }
    if (!has_lowercase) {
        return 0;
    }

    // Check if the password contains at least one digit
    int has_digit = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (password[i] >= '0' && password[i] <= '9') {
            has_digit = 1;
            break;
        }
    }
    if (!has_digit) {
        return 0;
    }

    // Check if the password contains at least one special character
    int has_special_character = 0;
    char special_characters[] = "!@#$%^&*()_-+={[}]|\\:;'\"<,>.?/";
    for (int i = 0; i < strlen(password); i++) {
        for (int j = 0; j < strlen(special_characters); j++) {
            if (password[i] == special_characters[j]) {
                has_special_character = 1;
                break;
            }
        }
        if (has_special_character) {
            break;
        }
    }
    if (!has_special_character) {
        return 0;
    }

    // If all the checks pass, then the password is strong
    return 1;
}

int main() {
    // Get the password from the user
    char password[100];
    printf("Enter your password: ");
    scanf("%s", password);

    // Check if the password is strong
    int is_strong = check_password_strength(password);

    // Print the result
    if (is_strong) {
        printf("Your password is strong.\n");
    } else {
        printf("Your password is weak.\n");
    }

    return 0;
}