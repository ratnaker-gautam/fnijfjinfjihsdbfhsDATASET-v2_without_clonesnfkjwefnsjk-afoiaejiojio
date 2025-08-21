//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: light-weight
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_PASSWORD_LENGTH 100

int is_password_valid(char *password)
{
    int length = strlen(password);

    if (length < 8 || length > MAX_PASSWORD_LENGTH)
        return 0;

    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_digit = 0;
    int has_special_char = 0;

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
        else if (!isalnum(c))
            has_special_char = 1;
    }

    if (!has_uppercase ||!has_lowercase ||!has_digit ||!has_special_char)
        return 0;

    return 1;
}

int main()
{
    char password[MAX_PASSWORD_LENGTH + 1];

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH + 1, stdin);

    if (is_password_valid(password))
        printf("Password is strong.\n");
    else
        printf("Password is weak.\n");

    return 0;
}