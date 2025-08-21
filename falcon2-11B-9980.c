//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: satisfied
#include <stdio.h>
#include <string.h>

#define MAX_PASSWORD_LEN 100

int main() {
    char password[MAX_PASSWORD_LEN];
    char *p = password;
    int length = 0;

    // Prompt user for password
    printf("Enter password: ");
    fgets(password, sizeof(password), stdin);

    // Remove trailing newline
    p = strchr(password, '\n');
    if (p!= NULL)
        *p = '\0';

    // Check for minimum password length
    if (strlen(password) < 6) {
        printf("Password too short!\n");
        return 1;
    }

    // Check for presence of lowercase, uppercase, digit, and special characters
    int has_lower = 0, has_upper = 0, has_digit = 0, has_special = 0;
    for (int i = 0; i < strlen(password); i++) {
        char c = password[i];
        if (islower(c)) has_lower = 1;
        if (isupper(c)) has_upper = 1;
        if (isdigit(c)) has_digit = 1;
        if (!isalnum(c)) has_special = 1;
    }

    // Check for password strength
    if (has_lower && has_upper && has_digit && has_special) {
        printf("Strong password!\n");
    } else if (has_lower && has_upper && has_digit) {
        printf("Weak password, should have at least one special character.\n");
    } else if (has_lower && has_upper && has_special) {
        printf("Weak password, should have at least one digit.\n");
    } else if (has_lower && has_digit && has_special) {
        printf("Weak password, should have at least one uppercase letter.\n");
    } else if (has_upper && has_digit && has_special) {
        printf("Weak password, should have at least one lowercase letter.\n");
    } else {
        printf("Weak password, should have at least two of the following: lowercase, uppercase, digit, special character.\n");
    }

    return 0;
}