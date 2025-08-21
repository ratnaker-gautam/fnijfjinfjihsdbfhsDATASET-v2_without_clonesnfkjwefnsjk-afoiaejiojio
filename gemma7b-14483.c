//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PASSWORD_LENGTH 20

int main()
{
    char password[PASSWORD_LENGTH];

    printf("Enter a password: ");
    fgets(password, PASSWORD_LENGTH, stdin);

    int strength = check_password_strength(password);

    switch (strength)
    {
        case 0:
            printf("Weak password\n");
            break;
        case 1:
            printf("Medium password\n");
            break;
        case 2:
            printf("Strong password\n");
            break;
        case 3:
            printf("Very strong password\n");
            break;
    }

    return 0;
}

int check_password_strength(char *password)
{
    int length = strlen(password);
    int has_upper = 0;
    int has_number = 0;
    int has_symbol = 0;

    for (int i = 0; i < length; i++)
    {
        if (isupper(password[i]))
            has_upper = 1;
        else if (isdigit(password[i]))
            has_number = 1;
        else if (ispunct(password[i]))
            has_symbol = 1;
    }

    if (length < 8)
        return 0;
    else if (has_upper && has_number)
        return 2;
    else if (has_upper || has_number)
        return 1;
    else
        return 0;
}