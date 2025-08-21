//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: cheerful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main()
{
    char password[20];
    int strength = 0;

    printf("Enter your password: ");
    scanf("%s", password);

    // Check for minimum length of 8 characters
    if (strlen(password) < 8)
    {
        strength = strength - 1;
        printf("Error: Password must be at least 8 characters long.\n");
    }

    // Check for presence of numbers
    if (!strchr(password, '0') && !strchr(password, '1') && !strchr(password, '2') &&
        !strchr(password, '3') && !strchr(password, '4') && !strchr(password, '5') &&
        !strchr(password, '6') && !strchr(password, '7') && !strchr(password, '8') &&
        !strchr(password, '9'))
    {
        strength = strength - 1;
        printf("Error: Password must contain a number.\n");
    }

    // Check for presence of uppercase letters
    if (!strchr(password, 'A') && !strchr(password, 'B') && !strchr(password, 'C') &&
        !strchr(password, 'D') && !strchr(password, 'E') && !strchr(password, 'F') &&
        !strchr(password, 'G') && !strchr(password, 'H') && !strchr(password, 'I') &&
        !strchr(password, 'J') && !strchr(password, 'K') && !strchr(password, 'L') &&
        !strchr(password, 'M') && !strchr(password, 'N') && !strchr(password, 'O') &&
        !strchr(password, 'P') && !strchr(password, 'Q') && !strchr(password, 'R') &&
        !strchr(password, 'S') && !strchr(password, 'T') && !strchr(password, 'U') &&
        !strchr(password, 'V') && !strchr(password, 'W') && !strchr(password, 'X') &&
        !strchr(password, 'Y') && !strchr(password, 'Z'))
    {
        strength = strength - 1;
        printf("Error: Password must contain an uppercase letter.\n");
    }

    // Check for presence of special characters
    if (!strchr(password, '$') && !strchr(password, '%') && !strchr(password, '&') &&
        !strchr(password, '(') && !strchr(password, ')') && !strchr(password, '*') &&
        !strchr(password, '+') && !strchr(password, ',') && !strchr(password, '-') &&
        !strchr(password, '.') && !strchr(password, '/') && !strchr(password, '}') &&
        !strchr(password, '~'))
    {
        strength = strength - 1;
        printf("Error: Password must contain a special character.\n");
    }

    // Calculate password strength
    switch (strength)
    {
        case 5:
            printf("Your password is very strong.\n");
            break;
        case 4:
            printf("Your password is strong.\n");
            break;
        case 3:
            printf("Your password is moderately strong.\n");
            break;
        case 2:
            printf("Your password is weak.\n");
            break;
        case 1:
            printf("Your password is very weak.\n");
            break;
    }

    return 0;
}