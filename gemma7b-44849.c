//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

int main()
{
    char pass[256];
    int strength = 0;

    printf("Enter your password: ");
    fgets(pass, 256, stdin);

    // Check for minimum length
    if (strlen(pass) < 8)
    {
        strength = strength - 1;
        printf("Error: Password must be at least 8 characters long.\n");
    }

    // Check for uppercase letter
    if (strchr(pass, 'A') || strchr(pass, 'B') || strchr(pass, 'C') || strchr(pass, 'D') || strchr(pass, 'E') || strchr(pass, 'F') || strchr(pass, 'G') || strchr(pass, 'H') || strchr(pass, 'I') || strchr(pass, 'J') || strchr(pass, 'K') || strchr(pass, 'L') || strchr(pass, 'M') || strchr(pass, 'N') || strchr(pass, 'O') || strchr(pass, 'P') || strchr(pass, 'Q') || strchr(pass, 'R') || strchr(pass, 'S') || strchr(pass, 'T') || strchr(pass, 'U') || strchr(pass, 'V') || strchr(pass, 'W') || strchr(pass, 'X') || strchr(pass, 'Y') || strchr(pass, 'Z'))
    {
        strength = strength - 1;
        printf("Error: Password must contain an uppercase letter.\n");
    }

    // Check for number
    if (strchr(pass, '0') || strchr(pass, '1') || strchr(pass, '2') || strchr(pass, '3') || strchr(pass, '4') || strchr(pass, '5') || strchr(pass, '6') || strchr(pass, '7') || strchr(pass, '8') || strchr(pass, '9'))
    {
        strength = strength - 1;
        printf("Error: Password must contain a number.\n");
    }

    // Check for special characters
    if (strchr(pass, '$') || strchr(pass, '%') || strchr(pass, '&') || strchr(pass, ')') || strchr(pass, '(') || strchr(pass, '*') || strchr(pass, '+') || strchr(pass, '-') || strchr(pass, '_') || strchr(pass, '`') || strchr(pass, '\'') || strchr(pass, '\\'))
    {
        strength = strength - 1;
        printf("Error: Password must contain a special character.\n");
    }

    // Calculate strength
    strength = strength * 2;

    // Print strength
    if (strength >= 80)
    {
        printf("Your password is very strong.\n");
    }
    else if (strength >= 60)
    {
        printf("Your password is strong.\n");
    }
    else if (strength >= 40)
    {
        printf("Your password is moderate.\n");
    }
    else
    {
        printf("Your password is weak.\n");
    }

    return 0;
}