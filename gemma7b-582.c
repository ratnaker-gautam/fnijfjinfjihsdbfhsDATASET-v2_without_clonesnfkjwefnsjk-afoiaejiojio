//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: real-life
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <ctype.h>

int main()
{
    char password[256];
    int strength = 0;

    printf("Enter a password: ");
    fgets(password, 256, stdin);

    // Check for minimum length
    if (strlen(password) < 8)
    {
        strength -= 1;
    }

    // Check for uppercase letter
    if (!isupper(password[0]))
    {
        strength -= 1;
    }

    // Check for lowercase letter
    if (!islower(password[0]))
    {
        strength -= 1;
    }

    // Check for number
    if (!isdigit(password[0]))
    {
        strength -= 1;
    }

    // Check for special character
    if (!ispunct(password[0]))
    {
        strength -= 1;
    }

    // Display strength
    switch (strength)
    {
        case 5:
            printf("Strength: Excellent\n");
            break;
        case 4:
            printf("Strength: Good\n");
            break;
        case 3:
            printf("Strength: Fair\n");
            break;
        case 2:
            printf("Strength: Weak\n");
            break;
        case 1:
            printf("Strength: Very Weak\n");
            break;
        default:
            printf("Error\n");
            break;
    }

    return 0;
}