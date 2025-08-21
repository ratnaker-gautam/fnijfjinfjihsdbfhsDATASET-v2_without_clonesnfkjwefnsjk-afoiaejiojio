//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: random
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

void password_strength(char *pass)
{
    int strength = 0;
    char lower, upper, number, symbol;

    lower = 0;
    upper = 0;
    number = 0;
    symbol = 0;

    for (int i = 0; pass[i] != '\0'; i++)
    {
        if (pass[i] >= 'a' && pass[i] <= 'z')
            lower = 1;
        else if (pass[i] >= 'A' && pass[i] <= 'Z')
            upper = 1;
        else if (pass[i] >= '0' && pass[i] <= '9')
            number = 1;
        else if (pass[i] >= '!' && pass[i] <= '~')
            symbol = 1;
    }

    if (lower && upper && number && symbol)
        strength = 5;
    else if (lower || upper || number || symbol)
        strength = 3;
    else
        strength = 1;

    switch (strength)
    {
        case 5:
            printf("Your password is very strong.\n");
            break;
        case 3:
            printf("Your password is moderately strong.\n");
            break;
        case 1:
            printf("Your password is weak.\n");
            break;
    }
}

int main()
{
    char password[20];

    printf("Enter your password: ");
    fgets(password, 20, stdin);

    password_strength(password);

    return 0;
}