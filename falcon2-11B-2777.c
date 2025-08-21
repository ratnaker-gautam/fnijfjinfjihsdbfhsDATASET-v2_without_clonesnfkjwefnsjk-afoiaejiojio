//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: safe
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to check password strength
int checkPasswordStrength(char *password)
{
    int minLength = 6;
    int maxLength = 16;
    int specialChar = 0;
    int upperCase = 0;
    int lowerCase = 0;

    int length = strlen(password);

    // Check length
    if (length < minLength || length > maxLength)
        return 0;

    // Check for at least one special character
    if (strchr(password, '!') || strchr(password, '@') ||
        strchr(password, '#') || strchr(password, '$') ||
        strchr(password, '%') || strchr(password, '&') ||
        strchr(password, '*') || strchr(password, '+') ||
        strchr(password, '-') || strchr(password, '=') ||
        strchr(password, '^') || strchr(password, '_') ||
        strchr(password, '`') || strchr(password, '~'))
        specialChar = 1;

    // Check for at least one uppercase letter
    for (int i = 0; i < length; i++)
    {
        if (isupper(password[i]))
            upperCase = 1;
    }

    // Check for at least one lowercase letter
    for (int i = 0; i < length; i++)
    {
        if (islower(password[i]))
            lowerCase = 1;
    }

    if (specialChar && upperCase && lowerCase)
        return 1;
    else
        return 0;
}

int main()
{
    char password[17];

    // Read password from user
    printf("Enter password: ");
    fgets(password, sizeof(password), stdin);

    // Check password strength
    int strength = checkPasswordStrength(password);

    // Print result
    if (strength == 1)
        printf("Password is strong.\n");
    else if (strength == 0)
        printf("Password is weak.\n");

    return 0;
}