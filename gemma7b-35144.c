//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: medieval
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 255

int main()
{
    char password[MAX_PASSWORD_LENGTH];
    int strength = 0;

    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    // Check for minimum length
    if (strlen(password) < 8)
    {
        strength -= 20;
    }

    // Check for uppercase letter
    if (isupper(password[0]) || isupper(password[1]))
    {
        strength += 10;
    }

    // Check for number
    if (isdigit(password[0]) || isdigit(password[1]))
    {
        strength += 10;
    }

    // Check for special character
    if (ispunct(password[0]) || ispunct(password[1]))
    {
        strength += 10;
    }

    // Calculate password strength
    strength = strength / 10;

    // Print password strength
    switch (strength)
    {
        case 0:
            printf("Your password is as weak as a troll's undergarment.\n");
            break;
        case 1:
            printf("Your password is as strong as a warrior's shield.\n");
            break;
        case 2:
            printf("Your password is as powerful as a dragon's breath.\n");
            break;
        case 3:
            printf("Your password is as secure as a castle against siege.\n");
            break;
        default:
            printf("Your password is as unbreakable as the walls of Mordor.\n");
            break;
    }

    return 0;
}