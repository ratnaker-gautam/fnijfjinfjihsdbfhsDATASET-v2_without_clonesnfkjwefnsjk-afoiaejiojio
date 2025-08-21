//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: inquisitive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define PASSWORD_MIN_LENGTH 8

int main()
{
    char password[PASSWORD_MIN_LENGTH];
    int password_strength = 0;
    int i = 0;

    printf("Enter a password: ");
    fgets(password, PASSWORD_MIN_LENGTH, stdin);

    // Check for minimum length
    if (strlen(password) < PASSWORD_MIN_LENGTH)
    {
        printf("Error: Password must be at least %d characters long.\n", PASSWORD_MIN_LENGTH);
        return 1;
    }

    // Check for uppercase letter
    for (i = 0; i < strlen(password); i++)
    {
        if (isupper(password[i]))
        {
            password_strength++;
        }
    }

    // Check for lowercase letter
    for (i = 0; i < strlen(password); i++)
    {
        if (islower(password[i]))
        {
            password_strength++;
        }
    }

    // Check for number
    for (i = 0; i < strlen(password); i++)
    {
        if (isdigit(password[i]))
        {
            password_strength++;
        }
    }

    // Check for special character
    for (i = 0; i < strlen(password); i++)
    {
        if (!isalnum(password[i]))
        {
            password_strength++;
        }
    }

    // Print password strength
    switch (password_strength)
    {
        case 0:
            printf("Password strength: Weak\n");
            break;
        case 1:
            printf("Password strength: Moderate\n");
            break;
        case 2:
            printf("Password strength: Good\n");
            break;
        case 3:
            printf("Password strength: Strong\n");
            break;
        default:
            printf("Error: Invalid password.\n");
            break;
    }

    return 0;
}