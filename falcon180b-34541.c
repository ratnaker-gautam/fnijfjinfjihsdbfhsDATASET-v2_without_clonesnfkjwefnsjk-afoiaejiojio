//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: Linus Torvalds
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_PASSWORD_LENGTH 64

int is_valid_password(char *password);

int main()
{
    char password[MAX_PASSWORD_LENGTH];

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    if (is_valid_password(password))
        printf("Your password is strong.\n");
    else
        printf("Your password is weak.\n");

    return 0;
}

int is_valid_password(char *password)
{
    int length = strlen(password);

    if (length < 8)
        return 0;

    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_digit = 0;
    int has_special = 0;

    for (int i = 0; i < length; i++)
    {
        char c = tolower(password[i]);

        if (isalpha(c))
        {
            if (isupper(c))
                has_uppercase = 1;
            else
                has_lowercase = 1;
        }
        else if (isdigit(c))
            has_digit = 1;
        else if (c == '!' || c == '@' || c == '#' || c == '$' || c == '%' ||
                 c == '&' || c == '*' || c == '?' || c == '-' || c == '+' ||
                 c == '=' || c == '^' || c == '_' || c == '~' || c == '|')
            has_special = 1;
    }

    if (has_uppercase && has_lowercase && has_digit && has_special)
        return 1;

    return 0;
}