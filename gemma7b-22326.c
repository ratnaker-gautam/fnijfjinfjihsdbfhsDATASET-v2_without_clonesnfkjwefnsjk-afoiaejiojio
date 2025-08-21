//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char password[256];
    int strength = 0;

    printf("Enter your password: ");
    fgets(password, 256, stdin);

    // Check for minimum length
    if (strlen(password) < 8)
    {
        strength = strength - 1;
        printf("Password too short, must be at least 8 characters.\n");
    }

    // Check for uppercase letter
    if (!strchr(password, 'A'))
    {
        strength = strength - 1;
        printf("Password lacks uppercase letter.\n");
    }

    // Check for lowercase letter
    if (!strchr(password, 'a'))
    {
        strength = strength - 1;
        printf("Password lacks lowercase letter.\n");
    }

    // Check for number
    if (!strchr(password, '0') || !strchr(password, '9'))
    {
        strength = strength - 1;
        printf("Password lacks number.\n");
    }

    // Check for special character
    if (!strchr(password, '$') && !strchr(password, '%') && !strchr(password, '^'))
    {
        strength = strength - 1;
        printf("Password lacks special character.\n");
    }

    // Print strength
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
    }

    return 0;
}