//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: systematic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASS_LEN 255

int main()
{
    char pass[MAX_PASS_LEN];

    // Get the password from the user
    printf("Enter your password: ");
    fgets(pass, MAX_PASS_LEN, stdin);

    // Check if the password meets the minimum requirements
    int strength = check_password_strength(pass);

    // Print the password strength
    switch (strength)
    {
        case 0:
            printf("Password is very weak.\n");
            break;
        case 1:
            printf("Password is weak.\n");
            break;
        case 2:
            printf("Password is moderate.\n");
            break;
        case 3:
            printf("Password is strong.\n");
            break;
        case 4:
            printf("Password is very strong.\n");
            break;
    }

    return 0;
}

int check_password_strength(char *pass)
{
    int len = strlen(pass);
    int has_upper = 0;
    int has_lower = 0;
    int has_num = 0;
    int has_special = 0;

    // Check for uppercase letters
    for (int i = 0; i < len; i++)
    {
        if (isupper(pass[i]))
        {
            has_upper = 1;
        }
    }

    // Check for lowercase letters
    for (int i = 0; i < len; i++)
    {
        if (islower(pass[i]))
        {
            has_lower = 1;
        }
    }

    // Check for numbers
    for (int i = 0; i < len; i++)
    {
        if (isdigit(pass[i]))
        {
            has_num = 1;
        }
    }

    // Check for special characters
    for (int i = 0; i < len; i++)
    {
        if (!isalnum(pass[i]))
        {
            has_special = 1;
        }
    }

    // Calculate the password strength
    int strength = 0;
    if (has_upper)
    {
        strength++;
    }
    if (has_lower)
    {
        strength++;
    }
    if (has_num)
    {
        strength++;
    }
    if (has_special)
    {
        strength++;
    }

    return strength;
}