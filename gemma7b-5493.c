//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main()
{
    char password[100];
    int strength = 0;

    printf("Enter your password: ");
    fgets(password, 100, stdin);

    // Check for minimum length
    if (strlen(password) < 8)
    {
        strength = strength - 1;
        printf("Password too short. Minimum 8 characters required.\n");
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
        strength = strength - 1;
        printf("Password lacks uppercase letter.\n");
    }

    // Check for number
    if (!strchr(password, '0') && !strchr(password, '1') && !strchr(password, '2') &&
        !strchr(password, '3') && !strchr(password, '4') && !strchr(password, '5') &&
        !strchr(password, '6') && !strchr(password, '7') && !strchr(password, '8') &&
        !strchr(password, '9'))
    {
        strength = strength - 1;
        printf("Password lacks number.\n");
    }

    // Check for special character
    if (!strchr(password, '$') && !strchr(password, '%') && !strchr(password, '&') &&
        !strchr(password, '(') && !strchr(password, ')') && !strchr(password, '*') &&
        !strchr(password, '+') && !strchr(password, '-') && !strchr(password, '.') &&
        !strchr(password, '/') && !strchr(password, '}') && !strchr(password, '['))
    {
        strength = strength - 1;
        printf("Password lacks special character.\n");
    }

    // Display strength
    switch (strength)
    {
        case 5:
            printf("Password strength: Excellent!\n");
            break;
        case 4:
            printf("Password strength: Good.\n");
            break;
        case 3:
            printf("Password strength: Fair.\n");
            break;
        case 2:
            printf("Password strength: Weak.\n");
            break;
        case 1:
            printf("Password strength: Very Weak.\n");
            break;
        default:
            printf("Error.\n");
            break;
    }

    return 0;
}