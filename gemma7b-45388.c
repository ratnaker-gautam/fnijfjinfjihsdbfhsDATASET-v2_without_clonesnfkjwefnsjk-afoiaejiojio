//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: optimized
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
        strength -= 10;
    }

    // Check for presence of numbers
    if (!strchr(password, '0') && !strchr(password, '1') && !strchr(password, '2') &&
        !strchr(password, '3') && !strchr(password, '4') && !strchr(password, '5') &&
        !strchr(password, '6') && !strchr(password, '7') && !strchr(password, '8') &&
        !strchr(password, '9'))
    {
        strength -= 20;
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
        strength -= 20;
    }

    // Check for presence of special characters
    if (!strchr(password, '$') && !strchr(password, '%') && !strchr(password, '&') &&
        !strchr(password, '(') && !strchr(password, ')') && !strchr(password, '*') &&
        !strchr(password, '+') && !strchr(password, '-') && !strchr(password, '/') &&
        !strchr(password, '\\') && !strchr(password, '|'))
    {
        strength -= 10;
    }

    // Calculate strength percentage
    strength = (strength / 100) * 100;

    // Print strength percentage
    printf("Password strength: %d%%", strength);

    return 0;
}