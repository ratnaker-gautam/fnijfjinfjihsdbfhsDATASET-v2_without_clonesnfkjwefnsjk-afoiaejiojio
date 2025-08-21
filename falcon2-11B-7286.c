//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: sophisticated
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to check the password strength
int checkPasswordStrength(char *password) {
    int length = strlen(password);
    int uppercaseCount = 0;
    int lowercaseCount = 0;
    int digitCount = 0;
    int specialCharCount = 0;
    int totalCount = 0;

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            uppercaseCount++;
        } else if (islower(password[i])) {
            lowercaseCount++;
        } else if (isdigit(password[i])) {
            digitCount++;
        } else {
            totalCount++;
        }
    }

    // Check for password length
    if (length < 8) {
        return 0;
    }

    // Check for uppercase and lowercase characters
    if (uppercaseCount < 2 || lowercaseCount < 2) {
        return 0;
    }

    // Check for digits
    if (digitCount < 2) {
        return 0;
    }

    // Check for special characters
    if (totalCount < 2) {
        return 0;
    }

    return 1;
}

int main() {
    char *password = "P@ssw0rd";
    int strength = checkPasswordStrength(password);
    if (strength == 1) {
        printf("The password is strong.\n");
    } else {
        printf("The password is weak.\n");
    }
    return 0;
}