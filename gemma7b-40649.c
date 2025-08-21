//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASS_LEN 255

int main()
{
    char password[MAX_PASS_LEN];
    int i, strength = 0, min_length = 8, max_length = 16;

    printf("Enter your password: ");
    fgets(password, MAX_PASS_LEN, stdin);

    // Check password length
    if (strlen(password) < min_length || strlen(password) > max_length)
    {
        printf("Error: Password length is out of range.\n");
        return 1;
    }

    // Check for uppercase letters
    for (i = 0; i < strlen(password); i++)
    {
        if (isupper(password[i]))
            strength++;
    }

    // Check for lowercase letters
    for (i = 0; i < strlen(password); i++)
    {
        if (islower(password[i]))
            strength++;
    }

    // Check for numbers
    for (i = 0; i < strlen(password); i++)
    {
        if (isdigit(password[i]))
            strength++;
    }

    // Check for special characters
    for (i = 0; i < strlen(password); i++)
    {
        if (ispunct(password[i]))
            strength++;
    }

    // Calculate password strength
    strength = strength / 4;

    // Display password strength
    switch (strength)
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
        default:
            printf("Error: Invalid password strength.\n");
            break;
    }

    return 0;
}