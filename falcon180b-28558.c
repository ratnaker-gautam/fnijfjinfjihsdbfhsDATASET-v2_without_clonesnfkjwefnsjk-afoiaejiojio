//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: interoperable
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 100 // Maximum length of password

int main() {
    char password[MAX_LENGTH + 1]; // Add 1 for null terminator
    int length;

    // Prompt user for password
    printf("Enter password: ");
    fgets(password, MAX_LENGTH + 1, stdin);

    // Remove newline character from input
    password[strcspn(password, "\n")] = '\0';

    // Get length of password
    length = strlen(password);

    // Check for special characters
    int has_special_chars = 0;
    for (int i = 0; i < length; i++) {
        if (!isalnum(password[i])) {
            has_special_chars = 1;
            break;
        }
    }

    // Check for uppercase letters
    int has_uppercase = 0;
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            has_uppercase = 1;
            break;
        }
    }

    // Check for lowercase letters
    int has_lowercase = 0;
    for (int i = 0; i < length; i++) {
        if (islower(password[i])) {
            has_lowercase = 1;
            break;
        }
    }

    // Check for numbers
    int has_numbers = 0;
    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            has_numbers = 1;
            break;
        }
    }

    // Determine password strength
    int strength = 0;
    if (length >= 8) {
        strength++;
    }
    if (has_special_chars) {
        strength++;
    }
    if (has_uppercase) {
        strength++;
    }
    if (has_lowercase) {
        strength++;
    }
    if (has_numbers) {
        strength++;
    }

    // Print password strength
    printf("Password strength: ");
    switch (strength) {
        case 0:
            printf("Very weak\n");
            break;
        case 1:
            printf("Weak\n");
            break;
        case 2:
            printf("Fair\n");
            break;
        case 3:
            printf("Good\n");
            break;
        case 4:
            printf("Strong\n");
            break;
        default:
            printf("Very strong\n");
            break;
    }

    return 0;
}