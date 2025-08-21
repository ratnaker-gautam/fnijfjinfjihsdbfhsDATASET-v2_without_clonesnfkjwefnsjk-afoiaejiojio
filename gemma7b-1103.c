//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: brave
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define MAX_PASS_LEN 255

int main()
{
    char pass[MAX_PASS_LEN];
    int pass_len = 0;

    printf("Enter a password: ");
    getline(pass, MAX_PASS_LEN, stdin);
    pass_len = strlen(pass);

    if (pass_len < 8)
    {
        printf("Password too short. Minimum 8 characters required.\n");
    }
    else if (pass_len > MAX_PASS_LEN)
    {
        printf("Password too long. Maximum %d characters allowed.\n", MAX_PASS_LEN);
    }
    else if (!strcmp(pass, "qwerty"))
    {
        printf("Weak password. Please use a different password.\n");
    }
    else if (hasUppercase(pass) && hasNumber(pass))
    {
        printf("Strong password. Meets all requirements.\n");
    }
    else
    {
        printf("Password does not meet requirements.\n");
    }

    return 0;
}

int hasUppercase(char *pass)
{
    for (int i = 0; pass[i] != '\0'; i++)
    {
        if (pass[i] >= 'A' && pass[i] <= 'Z')
        {
            return 1;
        }
    }

    return 0;
}

int hasNumber(char *pass)
{
    for (int i = 0; pass[i] != '\0'; i++)
    {
        if (pass[i] >= '0' && pass[i] <= '9')
        {
            return 1;
        }
    }

    return 0;
}