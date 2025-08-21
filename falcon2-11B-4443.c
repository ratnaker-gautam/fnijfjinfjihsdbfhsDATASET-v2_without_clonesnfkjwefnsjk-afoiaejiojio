//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: grateful
#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main() {
    char password[100];

    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);

    // Remove newline character from input
    password[strcspn(password, "\n")] = '\0';

    // Check for minimum length
    if (strlen(password) < 8) {
        printf("Password must be at least 8 characters long.\n");
        return 1;
    }

    // Check for at least one uppercase letter
    int hasUpper = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (isupper(password[i])) {
            hasUpper = 1;
        }
    }
    if (!hasUpper) {
        printf("Password must contain at least one uppercase letter.\n");
        return 1;
    }

    // Check for at least one lowercase letter
    int hasLower = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (islower(password[i])) {
            hasLower = 1;
        }
    }
    if (!hasLower) {
        printf("Password must contain at least one lowercase letter.\n");
        return 1;
    }

    // Check for at least one digit
    int hasDigit = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (isdigit(password[i])) {
            hasDigit = 1;
        }
    }
    if (!hasDigit) {
        printf("Password must contain at least one digit.\n");
        return 1;
    }

    // Check for at least one special character
    int hasSpecial = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (!isalnum(password[i])) {
            hasSpecial = 1;
        }
    }
    if (!hasSpecial) {
        printf("Password must contain at least one special character.\n");
        return 1;
    }

    // All requirements met
    printf("Password strength: Strong\n");

    return 0;
}