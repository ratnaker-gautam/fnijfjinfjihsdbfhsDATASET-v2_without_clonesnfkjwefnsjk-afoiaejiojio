//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char password[256];
    int strength = 0;

    printf("Enter a password: ");
    fgets(password, 256, stdin);

    // Check for minimum length
    if (strlen(password) < 8)
    {
        strength = strength - 1;
    }

    // Check for uppercase letter
    if (strchr(password, 'A') || strchr(password, 'B') || strchr(password, 'C') || strchr(password, 'D') || strchr(password, 'E') || strchr(password, 'F') || strchr(password, 'G') || strchr(password, 'H') || strchr(password, 'I') || strchr(password, 'J') || strchr(password, 'K') || strchr(password, 'L') || strchr(password, 'M') || strchr(password, 'N') || strchr(password, 'O') || strchr(password, 'P') || strchr(password, 'Q') || strchr(password, 'R') || strchr(password, 'S') || strchr(password, 'T') || strchr(password, 'U') || strchr(password, 'V') || strchr(password, 'W') || strchr(password, 'X') || strchr(password, 'Y') || strchr(password, 'Z'))
    {
        strength = strength - 1;
    }

    // Check for number
    if (strchr(password, '0') || strchr(password, '1') || strchr(password, '2') || strchr(password, '3') || strchr(password, '4') || strchr(password, '5') || strchr(password, '6') || strchr(password, '7') || strchr(password, '8') || strchr(password, '9'))
    {
        strength = strength - 1;
    }

    // Check for special character
    if (strchr(password, '$') || strchr(password, '%') || strchr(password, '&') || strchr(password, '*') || strchr(password, '(') || strchr(password, ')') || strchr(password, '-') || strchr(password, '_') || strchr(password, '+'))
    {
        strength = strength - 1;
    }

    // Calculate strength
    strength = strength * 10;

    // Print strength
    if (strength >= 80)
    {
        printf("Password strength: Very strong\n");
    }
    else if (strength >= 60)
    {
        printf("Password strength: Strong\n");
    }
    else if (strength >= 40)
    {
        printf("Password strength: Moderate\n");
    }
    else if (strength >= 20)
    {
        printf("Password strength: Weak\n");
    }
    else
    {
        printf("Password strength: Very weak\n");
    }

    return 0;
}