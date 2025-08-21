//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>

#define MAX_PASSWORD_LENGTH 100

char password_strength(char *password)
{
    int password_length = strlen(password);
    char strength = 'F';

    if (password_length >= 8)
    {
        strength = 'A';
    }
    else if (password_length >= 6)
    {
        strength = 'B';
    }
    else if (password_length >= 4)
    {
        strength = 'C';
    }
    else
    {
        strength = 'D';
    }

    return strength;
}

int main()
{
    char password[MAX_PASSWORD_LENGTH];

    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    char strength = password_strength(password);

    switch (strength)
    {
        case 'A':
            printf("Password strength: Strong\n");
            break;
        case 'B':
            printf("Password strength: Moderate\n");
            break;
        case 'C':
            printf("Password strength: Weak\n");
            break;
        case 'D':
            printf("Password strength: Very Weak\n");
            break;
    }

    return 0;
}