//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: careful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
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
        strength -= 1;
    }

    // Check for uppercase letter
    if (!strchr(password, 'A') && !strchr(password, 'a'))
    {
        strength -= 1;
    }

    // Check for lowercase letter
    if (!strchr(password, 'A') && !strchr(password, 'a'))
    {
        strength -= 1;
    }

    // Check for number
    if (!strchr(password, '0') && !strchr(password, '9'))
    {
        strength -= 1;
    }

    // Check for special character
    if (!strchr(password, '$') && !strchr(password, '&') &&
        !strchr(password, '%') && !strchr(password, '^'))
    {
        strength -= 1;
    }

    // Print strength
    switch (strength)
    {
        case 5:
            printf("Password strength: Excellent\n");
            break;
        case 4:
            printf("Password strength: Good\n");
            break;
        case 3:
            printf("Password strength: Fair\n");
            break;
        case 2:
            printf("Password strength: Weak\n");
            break;
        case 1:
            printf("Password strength: Very Weak\n");
            break;
    }

    return 0;
}