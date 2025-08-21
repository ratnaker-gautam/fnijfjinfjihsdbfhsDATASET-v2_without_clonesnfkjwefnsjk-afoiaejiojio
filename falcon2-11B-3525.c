//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: inquisitive
#include <stdio.h>
#include <string.h>

// Function to check the strength of a password
int password_strength(const char *password) {
    int min_length = 10;
    int min_length_reached = 0;
    int has_lowercase = 0;
    int has_uppercase = 0;
    int has_digit = 0;
    int has_special_char = 0;

    // Check if password is too short
    if (strlen(password) < min_length) {
        return 1;
    }

    // Check if password contains at least one lowercase letter
    for (int i = 0; i < strlen(password); i++) {
        if (islower(password[i])) {
            has_lowercase = 1;
        }
    }

    // Check if password contains at least one uppercase letter
    for (int i = 0; i < strlen(password); i++) {
        if (isupper(password[i])) {
            has_uppercase = 1;
        }
    }

    // Check if password contains at least one digit
    for (int i = 0; i < strlen(password); i++) {
        if (isdigit(password[i])) {
            has_digit = 1;
        }
    }

    // Check if password contains at least one special character
    for (int i = 0; i < strlen(password); i++) {
        if (isprint(password[i])) {
            if (!isdigit(password[i]) &&!islower(password[i]) &&!isupper(password[i]) &&!isxdigit(password[i])) {
                has_special_char = 1;
            }
        }
    }

    // Check if password is at least 10 characters long
    if (strlen(password) >= min_length) {
        min_length_reached = 1;
    }

    // Calculate the strength of the password
    int strength = min_length_reached + has_lowercase + has_uppercase + has_digit + has_special_char;

    // Return the strength of the password
    return strength;
}

// Main function to test the password_strength function
int main() {
    char password[100];
    printf("Enter a password: ");
    fgets(password, sizeof(password), stdin);

    // Remove newline character from the password
    password[strcspn(password, "\n")] = '\0';

    int strength = password_strength(password);
    printf("Password strength: %d\n", strength);

    return 0;
}