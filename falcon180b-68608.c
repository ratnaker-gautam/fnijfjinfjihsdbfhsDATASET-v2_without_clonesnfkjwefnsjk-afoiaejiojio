//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 64
#define MIN_PASSWORD_LENGTH 8

// Check if a character is a letter
#define isLetter(c) (isalpha(c) || c == '\'')

// Check if a character is a digit
#define isDigit(c) (isdigit(c))

// Check if a character is a special character
#define isSpecial(c) (strchr("!@#$%^&*()_-=+[{]}\\|;:'\",<.>/?", c)!= NULL)

int main() {
    char password[MAX_PASSWORD_LENGTH];

    // Prompt the user for a password
    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    // Remove the newline character from the input
    password[strcspn(password, "\n")] = '\0';

    // Check if the password meets the minimum length requirement
    if (strlen(password) < MIN_PASSWORD_LENGTH) {
        printf("Error: Password must be at least %d characters long.\n", MIN_PASSWORD_LENGTH);
        return 1;
    }

    // Check if the password contains at least one letter, one digit, and one special character
    if (!isLetter(password[0]) ||!isDigit(password[1]) ||!isSpecial(password[2])) {
        printf("Error: Password must contain at least one letter, one digit, and one special character.\n");
        return 1;
    }

    // Check the strength of the password
    int letterCount = 0;
    int digitCount = 0;
    int specialCount = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (isLetter(password[i])) {
            letterCount++;
        } else if (isDigit(password[i])) {
            digitCount++;
        } else if (isSpecial(password[i])) {
            specialCount++;
        }
    }

    int totalCount = letterCount + digitCount + specialCount;
    int strength = 0;

    if (totalCount >= 8) {
        strength++;
    }
    if (totalCount >= 12) {
        strength++;
    }
    if (totalCount >= 16) {
        strength++;
    }

    printf("Password strength: %d/%d\n", strength, 3);

    return 0;
}