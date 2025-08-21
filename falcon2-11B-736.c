//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: sophisticated
#include <stdio.h>
#include <string.h>

#define MIN_PASSWORD_LENGTH 6
#define MAX_PASSWORD_LENGTH 20
#define MIN_LOWER_CASE_LETTERS 1
#define MIN_UPPER_CASE_LETTERS 1
#define MIN_NUMBERS 1
#define MIN_SPECIAL_CHARACTERS 1

int checkPasswordStrength(char password[]) {
    int lowerCaseCount = 0;
    int upperCaseCount = 0;
    int numberCount = 0;
    int specialCharCount = 0;
    int length = strlen(password);

    // Check for minimum length
    if (length < MIN_PASSWORD_LENGTH) {
        return -1;
    }

    // Check for minimum lower case letters
    for (int i = 0; i < length; i++) {
        if (password[i] >= 'a' && password[i] <= 'z') {
            lowerCaseCount++;
        }
    }
    if (lowerCaseCount < MIN_LOWER_CASE_LETTERS) {
        return -1;
    }

    // Check for minimum upper case letters
    for (int i = 0; i < length; i++) {
        if (password[i] >= 'A' && password[i] <= 'Z') {
            upperCaseCount++;
        }
    }
    if (upperCaseCount < MIN_UPPER_CASE_LETTERS) {
        return -1;
    }

    // Check for minimum numbers
    for (int i = 0; i < length; i++) {
        if (password[i] >= '0' && password[i] <= '9') {
            numberCount++;
        }
    }
    if (numberCount < MIN_NUMBERS) {
        return -1;
    }

    // Check for minimum special characters
    for (int i = 0; i < length; i++) {
        if (!isalnum(password[i])) {
            specialCharCount++;
        }
    }
    if (specialCharCount < MIN_SPECIAL_CHARACTERS) {
        return -1;
    }

    // Check for maximum length
    if (length > MAX_PASSWORD_LENGTH) {
        return -1;
    }

    return 0;
}

int main() {
    char password[MAX_PASSWORD_LENGTH];
    printf("Enter password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    // Remove trailing newline character
    password[strcspn(password, "\n")] = '\0';

    int strength = checkPasswordStrength(password);
    if (strength == -1) {
        printf("Password is too weak.\n");
    } else {
        printf("Password strength: %d\n", strength);
    }

    return 0;
}