//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: thoughtful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main()
{
    char password[256];
    int strength = 0;

    printf("Enter a password: ");
    fgets(password, 256, stdin);

    // Check for minimum length of 8 characters
    if (strlen(password) < 8)
    {
        strength = strength - 1;
    }

    // Check for uppercase letter
    if (strchr(password, 'A') || strchr(password, 'B') || strchr(password, 'C') ||
        strchr(password, 'D') || strchr(password, 'E') || strchr(password, 'F') ||
        strchr(password, 'G') || strchr(password, 'H') || strchr(password, 'I') ||
        strchr(password, 'J') || strchr(password, 'K') || strchr(password, 'L') ||
        strchr(password, 'M') || strchr(password, 'N') || strchr(password, 'O') ||
        strchr(password, 'P') || strchr(password, 'Q') || strchr(password, 'R') ||
        strchr(password, 'S') || strchr(password, 'T') || strchr(password, 'U') ||
        strchr(password, 'V') || strchr(password, 'W') || strchr(password, 'X') ||
        strchr(password, 'Y') || strchr(password, 'Z'))
    {
        strength = strength - 1;
    }

    // Check for number
    if (strchr(password, '0') || strchr(password, '1') || strchr(password, '2') ||
        strchr(password, '3') || strchr(password, '4') || strchr(password, '5') ||
        strchr(password, '6') || strchr(password, '7') || strchr(password, '8') ||
        strchr(password, '9'))
    {
        strength = strength - 1;
    }

    // Check for special characters
    if (strchr(password, '$') || strchr(password, '%') || strchr(password, '&') ||
        strchr(password, '(') || strchr(password, ')') || strchr(password, '*') ||
        strchr(password, '+') || strchr(password, '-') || strchr(password, '/') ||
        strchr(password, ':'))
    {
        strength = strength - 1;
    }

    // Print strength
    if (strength == 5)
    {
        printf("Your password is very strong.\n");
    }
    else if (strength == 4)
    {
        printf("Your password is strong.\n");
    }
    else if (strength == 3)
    {
        printf("Your password is medium.\n");
    }
    else if (strength == 2)
    {
        printf("Your password is weak.\n");
    }
    else if (strength == 1)
    {
        printf("Your password is very weak.\n");
    }

    return 0;
}