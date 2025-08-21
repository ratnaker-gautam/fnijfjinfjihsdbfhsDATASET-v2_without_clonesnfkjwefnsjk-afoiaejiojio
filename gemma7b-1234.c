//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: satisfied
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PASSWORD_LENGTH 255

int main()
{
    char password[MAX_PASSWORD_LENGTH];
    int password_length;
    int strength = 0;

    printf("Enter a password: ");
    scanf("%s", password);
    password_length = strlen(password);

    // Check password length
    if (password_length < 8)
    {
        strength -= 1;
    }

    // Check for uppercase letter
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
        strength -= 1;
    }

    // Check for number
    if (!strchr(password, '0') && !strchr(password, '1') && !strchr(password, '2') &&
        !strchr(password, '3') && !strchr(password, '4') && !strchr(password, '5') &&
        !strchr(password, '6') && !strchr(password, '7') && !strchr(password, '8') &&
        !strchr(password, '9'))
    {
        strength -= 1;
    }

    // Check for special character
    if (!strchr(password, '$') && !strchr(password, '%') && !strchr(password, '&') &&
        !strchr(password, '(') && !strchr(password, ')') && !strchr(password, '*') &&
        !strchr(password, '+') && !strchr(password, '-') && !strchr(password, '.') &&
        !strchr(password, '/'))
    {
        strength -= 1;
    }

    // Display strength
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