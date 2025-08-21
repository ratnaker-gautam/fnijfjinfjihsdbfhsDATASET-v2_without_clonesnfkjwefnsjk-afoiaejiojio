//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: minimalist
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_PASSWORD_LEN 100

int main()
{
    char password[MAX_PASSWORD_LEN + 1];
    int length, i;

    printf("Enter password: ");
    fgets(password, MAX_PASSWORD_LEN + 1, stdin);
    length = strlen(password);

    // Check for minimum length
    if (length < 8)
    {
        printf("Password is too short.\n");
        return 1;
    }

    // Check for maximum length
    if (length > MAX_PASSWORD_LEN)
    {
        printf("Password is too long.\n");
        return 1;
    }

    // Check for uppercase letters
    int has_uppercase = 0;
    for (i = 0; i < length; i++)
    {
        if (isupper(password[i]))
        {
            has_uppercase = 1;
            break;
        }
    }
    if (!has_uppercase)
    {
        printf("Password must contain at least one uppercase letter.\n");
        return 1;
    }

    // Check for lowercase letters
    int has_lowercase = 0;
    for (i = 0; i < length; i++)
    {
        if (islower(password[i]))
        {
            has_lowercase = 1;
            break;
        }
    }
    if (!has_lowercase)
    {
        printf("Password must contain at least one lowercase letter.\n");
        return 1;
    }

    // Check for digits
    int has_digits = 0;
    for (i = 0; i < length; i++)
    {
        if (isdigit(password[i]))
        {
            has_digits = 1;
            break;
        }
    }
    if (!has_digits)
    {
        printf("Password must contain at least one digit.\n");
        return 1;
    }

    // Check for special characters
    int has_special_chars = 0;
    const char special_chars[] = "!@#$%^&*()_+-=[]{}|;:,.<>? ";
    for (i = 0; i < length; i++)
    {
        if (strchr(special_chars, password[i])!= NULL)
        {
            has_special_chars = 1;
            break;
        }
    }
    if (!has_special_chars)
    {
        printf("Password must contain at least one special character.\n");
        return 1;
    }

    printf("Password is strong.\n");
    return 0;
}