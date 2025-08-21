//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>
#include <ctype.h>

int isDigit(char c) {
    return (c >= '0' && c <= '9');
}

int isLowercase(char c) {
    return (c >= 'a' && c <= 'z');
}

int isUppercase(char c) {
    return (c >= 'A' && c <= 'Z');
}

int isSpecialChar(char c) {
    return!(isDigit(c) || isLowercase(c) || isUppercase(c));
}

int checkPasswordStrength(char* password) {
    int numDigits = 0;
    int numLowercase = 0;
    int numUppercase = 0;
    int numSpecialChars = 0;

    for (int i = 0; i < strlen(password); i++) {
        char c = password[i];
        if (isDigit(c))
            numDigits++;
        else if (isLowercase(c))
            numLowercase++;
        else if (isUppercase(c))
            numUppercase++;
        else if (isSpecialChar(c))
            numSpecialChars++;
    }

    int minLength = 8;
    int minDigits = 1;
    int minLowercase = 1;
    int minUppercase = 1;
    int minSpecialChars = 1;

    int strength = 0;

    if (strlen(password) >= minLength)
        strength++;

    if (numDigits >= minDigits)
        strength++;

    if (numLowercase >= minLowercase)
        strength++;

    if (numUppercase >= minUppercase)
        strength++;

    if (numSpecialChars >= minSpecialChars)
        strength++;

    if (strength == 4)
        return 1;
    else if (strength == 3)
        return 2;
    else if (strength == 2)
        return 3;
    else if (strength == 1)
        return 4;
    else
        return 0;
}

int main() {
    char password[100];
    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';

    int strength = checkPasswordStrength(password);

    if (strength == 1)
        printf("Strong Password.\n");
    else if (strength == 2)
        printf("Weak Password.\n");
    else if (strength == 3)
        printf("Very Weak Password.\n");
    else if (strength == 4)
        printf("Very Weak Password.\n");
    else
        printf("Password is invalid.\n");

    return 0;
}