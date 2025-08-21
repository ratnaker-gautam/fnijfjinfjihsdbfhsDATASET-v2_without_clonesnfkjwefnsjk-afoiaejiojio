//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PASSWORD_LENGTH 10

int main()
{
    char password[MAX_PASSWORD_LENGTH];
    int password_strength = 0;

    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    // Check for minimum length
    if (strlen(password) < 8)
    {
        password_strength = -1;
        printf("Error: Password must be at least 8 characters long.\n");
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
        password_strength = -2;
        printf("Error: Password must contain an uppercase letter.\n");
    }

    // Check for number
    if (strchr(password, '0') || strchr(password, '1') || strchr(password, '2') ||
        strchr(password, '3') || strchr(password, '4') || strchr(password, '5') ||
        strchr(password, '6') || strchr(password, '7') || strchr(password, '8') ||
        strchr(password, '9'))
    {
        password_strength = -3;
        printf("Error: Password must contain a number.\n");
    }

    // Check for special characters
    if (strchr(password, '$') || strchr(password, '%') || strchr(password, '&') ||
        strchr(password, ')') || strchr(password, '(') || strchr(password, ')') ||
        strchr(password, '+') || strchr(password, '-') || strchr(password, '=') ||
        strchr(password, '?') || strchr(password, '*'))
    {
        password_strength = -4;
        printf("Error: Password must not contain special characters.\n");
    }

    // Check for uniqueness
    if (!unique_password(password))
    {
        password_strength = -5;
        printf("Error: Password is not unique.\n");
    }

    // Calculate strength
    switch (password_strength)
    {
        case -1:
            printf("Password Strength: Weak\n");
            break;
        case -2:
            printf("Password Strength: Moderate\n");
            break;
        case -3:
            printf("Password Strength: Strong\n");
            break;
        case -4:
            printf("Password Strength: Very Strong\n");
            break;
        case -5:
            printf("Password Strength: Unacceptable\n");
            break;
        default:
            printf("Password Strength: Excellent\n");
            break;
    }

    return 0;
}

int unique_password(char *password)
{
    int i, j, flag = 0;

    for (i = 0; password[i] != '\0'; i++)
    {
        for (j = 0; j < i; j++)
        {
            if (password[i] == password[j])
            {
                flag = 1;
            }
        }
    }

    return !flag;
}