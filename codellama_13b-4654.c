//Code Llama-13B DATASET v1.0 Category: Password Strength Checker ; Style: curious
/*
 * A unique C Password Strength Checker example program in a curious style.
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define PASSWORD_MIN_LENGTH 8
#define PASSWORD_MAX_LENGTH 16
#define PASSWORD_REQUIRED_CHARS 3
#define PASSWORD_REQUIRED_SPECIAL_CHARS 2

int main() {
    char password[PASSWORD_MAX_LENGTH + 1];
    int password_length;
    int has_uppercase, has_lowercase, has_numbers, has_special_chars;

    // Ask for password
    printf("Enter a password: ");
    fgets(password, PASSWORD_MAX_LENGTH + 1, stdin);
    password_length = strlen(password);

    // Check password length
    if (password_length < PASSWORD_MIN_LENGTH) {
        printf("Password too short. Please enter a password with at least %d characters.\n", PASSWORD_MIN_LENGTH);
        return 1;
    }

    // Check for required characters
    has_uppercase = has_lowercase = has_numbers = has_special_chars = 0;
    for (int i = 0; i < password_length; i++) {
        if (isupper(password[i])) {
            has_uppercase = 1;
        } else if (islower(password[i])) {
            has_lowercase = 1;
        } else if (isdigit(password[i])) {
            has_numbers = 1;
        } else if (!isalnum(password[i])) {
            has_special_chars = 1;
        }
    }

    if (has_uppercase + has_lowercase + has_numbers + has_special_chars < PASSWORD_REQUIRED_CHARS) {
        printf("Password too weak. Please enter a password with at least %d of the following characters: uppercase, lowercase, numbers, special characters.\n", PASSWORD_REQUIRED_CHARS);
        return 1;
    }

    if (has_special_chars < PASSWORD_REQUIRED_SPECIAL_CHARS) {
        printf("Password too weak. Please enter a password with at least %d special characters.\n", PASSWORD_REQUIRED_SPECIAL_CHARS);
        return 1;
    }

    printf("Password is strong!\n");
    return 0;
}