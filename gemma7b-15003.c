//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWD_LENGTH 255

int main()
{
    char passwd[MAX_PASSWD_LENGTH];

    printf("Enter a password: ");
    fgets(passwd, MAX_PASSWD_LENGTH, stdin);

    int password_strength = check_password_strength(passwd);

    switch (password_strength)
    {
        case 0:
            printf("Password is too weak. Please use at least one uppercase letter, one lowercase letter, and one number.\n");
            break;
        case 1:
            printf("Password is weak. Please use more characters.\n");
            break;
        case 2:
            printf("Password is moderate. It has some strength, but could be improved.\n");
            break;
        case 3:
            printf("Password is strong. It has a good mix of characters.\n");
            break;
        case 4:
            printf("Password is very strong. It has all the characters you need for a strong password.\n");
            break;
        default:
            printf("Error: Invalid password strength.\n");
            break;
    }

    return 0;
}

int check_password_strength(char *passwd)
{
    int strength = 0;
    int i;

    for (i = 0; passwd[i] != '\0'; i++)
    {
        if (isupper(passwd[i]))
            strength++;
        else if (islower(passwd[i]))
            strength++;
        else if (isdigit(passwd[i]))
            strength++;
    }

    if (strength >= 3)
        strength = 4;

    return strength;
}