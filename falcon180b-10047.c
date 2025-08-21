//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: interoperable
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 100
#define MIN_LENGTH 8
#define MIN_NUM_DIGITS 1
#define MIN_NUM_UPPERCASE 1
#define MIN_NUM_LOWERCASE 1
#define MIN_NUM_SPECIAL 1

int is_valid(char *password)
{
    int length = strlen(password);
    int num_digits = 0;
    int num_uppercase = 0;
    int num_lowercase = 0;
    int num_special = 0;

    if (length < MIN_LENGTH)
    {
        printf("Password must be at least %d characters long.\n", MIN_LENGTH);
        return 0;
    }

    for (int i = 0; i < length; i++)
    {
        if (isdigit(password[i]))
        {
            num_digits++;
        }
        else if (isupper(password[i]))
        {
            num_uppercase++;
        }
        else if (islower(password[i]))
        {
            num_lowercase++;
        }
        else if (password[i] == '!'|| password[i] == '@' || password[i] == '#' || password[i] == '$' || password[i] == '%' || password[i] == '^' || password[i] == '&' || password[i] == '*' || password[i] == '? ')
        {
            num_special++;
        }
    }

    if (num_digits < MIN_NUM_DIGITS || num_uppercase < MIN_NUM_UPPERCASE || num_lowercase < MIN_NUM_LOWERCASE || num_special < MIN_NUM_SPECIAL)
    {
        printf("Password must contain at least %d digits, %d uppercase letters, %d lowercase letters, and %d special characters.\n", MIN_NUM_DIGITS, MIN_NUM_UPPERCASE, MIN_NUM_LOWERCASE, MIN_NUM_SPECIAL);
        return 0;
    }

    return 1;
}

int main()
{
    char password[MAX_LENGTH];
    printf("Enter your password: ");
    scanf("%s", password);

    if (is_valid(password))
    {
        printf("Password is strong.\n");
    }
    else
    {
        printf("Password is weak.\n");
    }

    return 0;
}