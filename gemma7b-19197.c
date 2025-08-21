//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: all-encompassing
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

int main()
{
    char password[256];
    int i, strength = 0;
    printf("Enter a password: ");
    fgets(password, 256, stdin);

    for (i = 0; password[i] != '\0'; i++)
    {
        // Check for uppercase letter
        if (isupper(password[i]))
            strength++;

        // Check for lowercase letter
        if (islower(password[i]))
            strength++;

        // Check for number
        if (isdigit(password[i]))
            strength++;

        // Check for special character
        if (ispunct(password[i]))
            strength++;
    }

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