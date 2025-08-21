//Code Llama-13B DATASET v1.0 Category: Password Strength Checker ; Style: synchronous
// Password strength checker

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 128

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length, uppercase, lowercase, digits, special;

    // Prompt user for password
    printf("Enter password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    // Remove trailing newline
    password[strcspn(password, "\n")] = '\0';

    // Check length
    length = strlen(password);
    if (length < 8) {
        printf("Password is too short.\n");
        return 1;
    }

    // Check for uppercase letters
    uppercase = 0;
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            uppercase = 1;
            break;
        }
    }
    if (!uppercase) {
        printf("Password must contain at least one uppercase letter.\n");
        return 1;
    }

    // Check for lowercase letters
    lowercase = 0;
    for (int i = 0; i < length; i++) {
        if (islower(password[i])) {
            lowercase = 1;
            break;
        }
    }
    if (!lowercase) {
        printf("Password must contain at least one lowercase letter.\n");
        return 1;
    }

    // Check for digits
    digits = 0;
    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            digits = 1;
            break;
        }
    }
    if (!digits) {
        printf("Password must contain at least one digit.\n");
        return 1;
    }

    // Check for special characters
    special = 0;
    for (int i = 0; i < length; i++) {
        if (!isalnum(password[i])) {
            special = 1;
            break;
        }
    }
    if (!special) {
        printf("Password must contain at least one special character.\n");
        return 1;
    }

    // Password is strong
    printf("Password is strong.\n");

    return 0;
}