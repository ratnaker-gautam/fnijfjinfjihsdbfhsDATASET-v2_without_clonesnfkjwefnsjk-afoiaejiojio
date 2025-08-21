//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: Dennis Ritchie
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_PASSWORD_LENGTH 64

// Function to check if a character is a letter
int isLetter(char c) {
    return ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'));
}

// Function to check if a character is a digit
int isDigit(char c) {
    return (c >= '0' && c <= '9');
}

// Function to check if a character is a special character
int isSpecialChar(char c) {
    return (c == '!' || c == '@' || c == '#' || c == '$' || c == '%' || c == '^' || c == '&' || c == '*' || c == '(' || c == ')' || c == '-' || c == '_' || c == '+' || c == '=' || c == '{' || c == '}' || c == '[' || c == ']' || c == '|' || c == ';' || c == ':' || c == '"' || c == '\'' || c == ',' || c == '.'|| c == '/' || c == '?' || c == '~');
}

// Function to check the strength of a password
int checkPasswordStrength(char* password) {
    int length = strlen(password);
    int hasLetter = 0;
    int hasDigit = 0;
    int hasSpecialChar = 0;

    for (int i = 0; i < length; i++) {
        if (isLetter(password[i])) {
            hasLetter = 1;
        } else if (isDigit(password[i])) {
            hasDigit = 1;
        } else if (isSpecialChar(password[i])) {
            hasSpecialChar = 1;
        }
    }

    if (length < 8) {
        return 1; // Weak
    } else if (length >= 8 && length < 12) {
        if (hasLetter && hasDigit) {
            return 2; // Moderate
        } else {
            return 1; // Weak
        }
    } else if (length >= 12 && hasLetter && hasDigit && hasSpecialChar) {
        return 3; // Strong
    } else {
        return 2; // Moderate
    }
}

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Enter your password: ");
    scanf("%s", password);

    int strength = checkPasswordStrength(password);

    switch (strength) {
        case 1:
            printf("Weak\n");
            break;
        case 2:
            printf("Moderate\n");
            break;
        case 3:
            printf("Strong\n");
            break;
    }

    return 0;
}