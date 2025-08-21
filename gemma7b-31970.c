//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: single-threaded
#include <stdio.h>
#include <string.h>
#include <unistd.h>

int main()
{
    char password[256];
    int strength = 0;

    printf("Enter your password: ");
    fgets(password, 256, stdin);

    // Check for minimum length
    if (strlen(password) < 8)
    {
        strength = strength - 1;
    }

    // Check for uppercase letter
    if (strchr(password, 'A') || strchr(password, 'B') || strchr(password, 'C')
        || strchr(password, 'D') || strchr(password, 'E') || strchr(password, 'F')
        || strchr(password, 'G') || strchr(password, 'H') || strchr(password, 'I')
        || strchr(password, 'J') || strchr(password, 'K') || strchr(password, 'L')
        || strchr(password, 'M') || strchr(password, 'N') || strchr(password, 'O')
        || strchr(password, 'P') || strchr(password, 'Q') || strchr(password, 'R')
        || strchr(password, 'S') || strchr(password, 'T') || strchr(password, 'U')
        || strchr(password, 'V') || strchr(password, 'W') || strchr(password, 'X')
        || strchr(password, 'Y') || strchr(password, 'Z'))
    {
        strength = strength - 1;
    }

    // Check for number
    if (strchr(password, '0') || strchr(password, '1') || strchr(password, '2')
        || strchr(password, '3') || strchr(password, '4') || strchr(password, '5')
        || strchr(password, '6') || strchr(password, '7') || strchr(password, '8')
        || strchr(password, '9'))
    {
        strength = strength - 1;
    }

    // Check for special characters
    if (strchr(password, '$') || strchr(password, '%') || strchr(password, '&')
        || strchr(password, '(') || strchr(password, ')') || strchr(password, '*')
        || strchr(password, '+') || strchr(password, ',') || strchr(password, '-'))
    {
        strength = strength - 1;
    }

    // Print strength
    switch (strength)
    {
        case 0:
            printf("Your password strength is very weak.\n");
            break;
        case 1:
            printf("Your password strength is weak.\n");
            break;
        case 2:
            printf("Your password strength is good.\n");
            break;
        case 3:
            printf("Your password strength is strong.\n");
            break;
        case 4:
            printf("Your password strength is very strong.\n");
            break;
    }

    return 0;
}