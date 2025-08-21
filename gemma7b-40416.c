//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: safe
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_PASS_LENGTH 255

typedef struct PasswordStrength
{
    int strength;
    char *message;
} PasswordStrength;

PasswordStrength checkPasswordStrength(char *password)
{
    PasswordStrength ps = {0, NULL};

    if (strlen(password) < 8)
    {
        ps.strength = 1;
        ps.message = "Password too short.";
    }
    else if (strlen(password) < 12)
    {
        ps.strength = 2;
        ps.message = "Password could be stronger.";
    }
    else if (strlen(password) < 16)
    {
        ps.strength = 3;
        ps.message = "Password is good.";
    }
    else
    {
        ps.strength = 4;
        ps.message = "Password is very strong.";
    }

    return ps;
}

int main()
{
    char password[MAX_PASS_LENGTH];

    printf("Enter a password: ");
    fgets(password, MAX_PASS_LENGTH, stdin);

    PasswordStrength ps = checkPasswordStrength(password);

    printf("Password strength: %d\n", ps.strength);
    printf("Message: %s\n", ps.message);

    return 0;
}