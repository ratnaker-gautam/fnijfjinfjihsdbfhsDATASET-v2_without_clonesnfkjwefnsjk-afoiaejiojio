//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: surprised
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

void password_strength(char *password)
{
    int strength = 0;
    char lowercase = 0, uppercase = 0, number = 0, symbol = 0;

    for (int i = 0; password[i] != '\0'; i++)
    {
        if (password[i] >= 'a' && password[i] <= 'z')
            lowercase = 1;
        else if (password[i] >= 'A' && password[i] <= 'Z')
            uppercase = 1;
        else if (password[i] >= '0' && password[i] <= '9')
            number = 1;
        else if (password[i] >= '!' && password[i] <= '~')
            symbol = 1;
    }

    if (lowercase && uppercase && number && symbol)
        strength = 5;
    else if (lowercase || uppercase || number || symbol)
        strength = 3;
    else
        strength = 1;

    switch (strength)
    {
        case 5:
            printf("Password strength: Very Strong\n");
            break;
        case 3:
            printf("Password strength: Moderate\n");
            break;
        case 1:
            printf("Password strength: Weak\n");
            break;
    }
}

int main()
{
    char password[256];

    printf("Enter your password: ");
    fgets(password, 256, stdin);

    password_strength(password);

    return 0;
}