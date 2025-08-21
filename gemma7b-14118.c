//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_PASSWORD_LENGTH 256

int main()
{
    char password[MAX_PASSWORD_LENGTH];
    int password_length;

    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    password_length = strlen(password);

    if (password_length < 8)
    {
        printf("Password too short, minimum 8 characters required.\n");
    } else if (password_length > MAX_PASSWORD_LENGTH)
    {
        printf("Password too long, maximum %d characters allowed.\n", MAX_PASSWORD_LENGTH);
    } else if (!isupper(password[0]) && !islower(password[0]) && !isdigit(password[0]))
    {
        printf("Password must start with a letter or number.\n");
    } else if (has_common_password(password))
    {
        printf("Password too common, please choose a different password.\n");
    } else
    {
        printf("Password acceptable.\n");
    }

    return 0;
}

int has_common_password(char *password)
{
    char *common_passwords[] = {"password", "qwerty", "123", "admin", "secret"};

    for (int i = 0; i < 5; i++)
    {
        if (strcmp(password, common_passwords[i]) == 0)
        {
            return 1;
        }
    }

    return 0;
}