//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>

#define PASSWORD_LENGTH 16

int main()
{
    char password[PASSWORD_LENGTH];
    int password_strength = 0;

    printf("Enter your password: ");
    fgets(password, PASSWORD_LENGTH, stdin);

    // Check for minimum length
    if (strlen(password) < PASSWORD_LENGTH)
    {
        printf("Password too short. Minimum %d characters required.\n", PASSWORD_LENGTH);
        return 1;
    }

    // Check for uppercase letter
    if (!strchr(password, 'A') && !strchr(password, 'a'))
    {
        printf("Password lacks uppercase letter.\n");
        password_strength++;
    }

    // Check for lowercase letter
    if (!strchr(password, 'A') && !strchr(password, 'a'))
    {
        printf("Password lacks lowercase letter.\n");
        password_strength++;
    }

    // Check for number
    if (!strchr(password, '0') || !strchr(password, '9'))
    {
        printf("Password lacks number.\n");
        password_strength++;
    }

    // Check for special character
    if (!strchr(password, '$') && !strchr(password, '&') && !strchr(password, '*'))
    {
        printf("Password lacks special character.\n");
        password_strength++;
    }

    // Calculate strength
    switch (password_strength)
    {
        case 0:
            printf("Password strength: Weak\n");
            break;
        case 1:
            printf("Password strength: Moderate\n");
            break;
        case 2:
            printf("Password strength: Strong\n");
            break;
        case 3:
            printf("Password strength: Very Strong\n");
            break;
    }

    return 0;
}