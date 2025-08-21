//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: complete
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdlib.h>

#define PASSWORD_LENGTH 8 // Minimum password length
#define PASSWORD_MAX_LENGTH 20 // Maximum password length
#define PASSWORD_MIN_CHARACTERS 3 // Minimum number of character types required
#define PASSWORD_MIN_UPPERCASE 1 // Minimum number of uppercase characters required
#define PASSWORD_MIN_LOWERCASE 1 // Minimum number of lowercase characters required
#define PASSWORD_MIN_NUMBERS 1 // Minimum number of numbers required
#define PASSWORD_MIN_SPECIAL 1 // Minimum number of special characters required

bool isPasswordValid(char *password);

int main() {
    char password[PASSWORD_MAX_LENGTH];
    printf("Enter your password: ");
    fgets(password, PASSWORD_MAX_LENGTH, stdin);
    password[strcspn(password, "\n")] = '\0'; // Remove newline character from input
    if (isPasswordValid(password)) {
        printf("Password is strong enough.\n");
    } else {
        printf("Password is not strong enough.\n");
    }
    return 0;
}

bool isPasswordValid(char *password) {
    int length = strlen(password);
    if (length < PASSWORD_LENGTH) {
        return false;
    }
    int uppercaseCount = 0;
    int lowercaseCount = 0;
    int numbersCount = 0;
    int specialCount = 0;
    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);
        if (c >= 'a' && c <= 'z') {
            lowercaseCount++;
        } else if (c >= 'A' && c <= 'Z') {
            uppercaseCount++;
        } else if (c >= '0' && c <= '9') {
            numbersCount++;
        } else if (c == '!' || c == '@' || c == '#' || c == '$' || c == '%' || c == '^' || c == '&' || c == '*') {
            specialCount++;
        }
    }
    if (uppercaseCount < PASSWORD_MIN_UPPERCASE || lowercaseCount < PASSWORD_MIN_LOWERCASE || numbersCount < PASSWORD_MIN_NUMBERS || specialCount < PASSWORD_MIN_SPECIAL) {
        return false;
    }
    return true;
}