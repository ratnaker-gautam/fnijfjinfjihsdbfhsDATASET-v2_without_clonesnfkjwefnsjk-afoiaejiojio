//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: Ada Lovelace
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length;

    // Prompt user for password
    printf("Please enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    // Remove newline character
    password[strcspn(password, "\n")] = '\0';

    // Get password length
    length = strlen(password);

    // Check password strength
    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_number = 0;
    int has_special_character = 0;

    for (int i = 0; i < length; i++) {
        if (isalpha(password[i])) {
            if (isupper(password[i])) {
                has_uppercase = 1;
            } else {
                has_lowercase = 1;
            }
        } else if (isdigit(password[i])) {
            has_number = 1;
        } else if (!isalnum(password[i])) {
            has_special_character = 1;
        }
    }

    // Determine password strength
    int strength = 0;
    if (length >= 8) {
        strength++;
    }
    if (has_uppercase && has_lowercase) {
        strength++;
    }
    if (has_number) {
        strength++;
    }
    if (has_special_character) {
        strength++;
    }

    // Print password strength
    printf("Your password strength is: ");
    if (strength == 0) {
        printf("Very Weak\n");
    } else if (strength == 1) {
        printf("Weak\n");
    } else if (strength == 2) {
        printf("Medium\n");
    } else if (strength == 3) {
        printf("Strong\n");
    } else {
        printf("Very Strong\n");
    }

    return 0;
}