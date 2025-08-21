//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main()
{
    char password[256];
    int strength = 0;
    printf("Enter a password: ");
    fgets(password, 256, stdin);

    // Check for minimum length of 8 characters
    if (strlen(password) < 8)
    {
        strength -= 1;
        printf("Error: Password must be at least 8 characters long.\n");
    }

    // Check for presence of uppercase letter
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
        printf("Error: Password must contain an uppercase letter.\n");
    }

    // Check for presence of numbers
    if (!strchr(password, '0') && !strchr(password, '1') && !strchr(password, '2') &&
        !strchr(password, '3') && !strchr(password, '4') && !strchr(password, '5') &&
        !strchr(password, '6') && !strchr(password, '7') && !strchr(password, '8') &&
        !strchr(password, '9'))
    {
        strength -= 1;
        printf("Error: Password must contain a number.\n");
    }

    // Check for presence of special characters
    if (!strchr(password, '$') && !strchr(password, '%') && !strchr(password, '^') &&
        !strchr(password, '&') && !strchr(password, '*'))
    {
        strength -= 1;
        printf("Error: Password must contain a special character.\n");
    }

    // Calculate strength level
    switch (strength)
    {
        case 5:
            printf("Strength: Excellent!\n");
            break;
        case 4:
            printf("Strength: Good.\n");
            break;
        case 3:
            printf("Strength: Fair.\n");
            break;
        case 2:
            printf("Strength: Weak.\n");
            break;
        case 1:
            printf("Strength: Very Weak.\n");
            break;
    }

    return 0;
}