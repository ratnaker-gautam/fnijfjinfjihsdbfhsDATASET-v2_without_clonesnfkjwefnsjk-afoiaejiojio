//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: Cryptic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to check the password strength
int check_password_strength(const char *password) {
    int length = strlen(password);
    int uppercase_count = 0, lowercase_count = 0, number_count = 0, special_char_count = 0;

    // Count the number of uppercase letters, lowercase letters, numbers, and special characters in the password
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            uppercase_count++;
        } else if (islower(password[i])) {
            lowercase_count++;
        } else if (isdigit(password[i])) {
            number_count++;
        } else if (isalnum(password[i])) {
            special_char_count++;
        }
    }

    // Check the password strength based on the criteria
    if (length < 8) {
        return 0; // Weak password
    } else if (uppercase_count == 0 && lowercase_count == 0) {
        return 0; // Weak password
    } else if (number_count == 0 && special_char_count == 0) {
        return 0; // Weak password
    } else {
        return 1; // Strong password
    }
}

int main() {
    char password[100];
    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);

    // Remove the newline character from the input
    password[strcspn(password, "\n")] = '\0';

    if (check_password_strength(password) == 1) {
        printf("Strong password!\n");
    } else {
        printf("Weak password!\n");
    }

    return 0;
}