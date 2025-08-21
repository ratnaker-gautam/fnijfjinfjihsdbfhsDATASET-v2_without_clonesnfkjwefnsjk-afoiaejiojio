//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 20
#define MIN_PASSWORD_LENGTH 8
#define NUM_UPPERCASE 26
#define NUM_LOWERCASE 26
#define NUM_NUMBERS 10
#define NUM_SPECIAL_CHARS 10

int isPasswordValid(char *password) {
    int hasUppercase = 0, hasLowercase = 0, hasNumber = 0, hasSpecialChar = 0;
    int length = strlen(password);

    if (length < MIN_PASSWORD_LENGTH || length > MAX_PASSWORD_LENGTH) {
        printf("Password must be between %d and %d characters long.\n", MIN_PASSWORD_LENGTH, MAX_PASSWORD_LENGTH);
        return 0;
    }

    for (int i = 0; i < length; i++) {
        if (isalpha(password[i])) {
            if (isupper(password[i])) {
                hasUppercase = 1;
            } else {
                hasLowercase = 1;
            }
        } else if (isdigit(password[i])) {
            hasNumber = 1;
        } else if (strchr("!@#$%^&*()_+-=[]{}|;:,.<>/?", password[i])) {
            hasSpecialChar = 1;
        }
    }

    if (!hasUppercase ||!hasLowercase ||!hasNumber ||!hasSpecialChar) {
        printf("Password must contain at least one uppercase letter, one lowercase letter, one number, and one special character.\n");
        return 0;
    }

    return 1;
}

int main() {
    char password[MAX_PASSWORD_LENGTH];
    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    if (isPasswordValid(password)) {
        printf("Your password is strong and secure.\n");
    } else {
        printf("Your password is not strong enough.\n");
    }

    return 0;
}