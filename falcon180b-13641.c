//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: all-encompassing
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_PASSWORD_LENGTH 100

int main()
{
    char password[MAX_PASSWORD_LENGTH];
    int length;

    printf("Enter a password to check its strength: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    length = strlen(password);

    if (length < 8)
    {
        printf("Password is too short.\n");
        return 1;
    }

    if (length > 20)
    {
        printf("Password is too long.\n");
        return 1;
    }

    if (!isalpha(password[0]))
    {
        printf("Password must start with a letter.\n");
        return 1;
    }

    if (!isalpha(password[length - 1]))
    {
        printf("Password must end with a letter.\n");
        return 1;
    }

    if (strspn(password, "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz")!= length)
    {
        printf("Password must contain only letters.\n");
        return 1;
    }

    if (strspn(password, "0123456789") == 0)
    {
        printf("Password must contain at least one number.\n");
        return 1;
    }

    if (strspn(password, "!@#$%^&*()_-+={}[]|\\:;\"'<>,.?/") == 0)
    {
        printf("Password must contain at least one special character.\n");
        return 1;
    }

    printf("Password is strong.\n");
    return 0;
}