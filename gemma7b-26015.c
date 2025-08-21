//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORD_LENGTH 256

int main()
{
    char password[MAX_PASSWORD_LENGTH];

    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    // Check if the password meets the following criteria:
    // - Minimum 8 characters
    // - At least 1 uppercase letter
    // - At least 1 number
    // - No special characters

    int password_strength = 0;
    if (strlen(password) >= 8)
    {
        password_strength++;
    }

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
        password_strength++;
    }

    if (strchr(password, '0') || strchr(password, '1') || strchr(password, '2') ||
        strchr(password, '3') || strchr(password, '4') || strchr(password, '5') ||
        strchr(password, '6') || strchr(password, '7') || strchr(password, '8') ||
        strchr(password, '9'))
    {
        password_strength++;
    }

    if (strchr(password, '$') || strchr(password, '%') || strchr(password, '^') ||
        strchr(password, '&') || strchr(password, '*'))
    {
        password_strength--;
    }

    switch (password_strength)
    {
        case 0:
            printf("Your password is very weak. Please choose a stronger password.\n");
            break;
        case 1:
            printf("Your password is weak. Please choose a stronger password.\n");
            break;
        case 2:
            printf("Your password is moderate. It meets the minimum criteria, but could be improved.\n");
            break;
        case 3:
            printf("Your password is strong. It meets all of the criteria.\n");
            break;
    }

    return 0;
}