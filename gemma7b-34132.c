//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: relaxed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_PASSWORD_LENGTH 255

typedef enum password_strength {
    WEAK,
    MODERATE,
    STRONG,
    VERY_STRONG
} password_strength_t;

password_strength_t check_password_strength(char *password)
{
    int password_length = strlen(password);
    int has_upper_case = 0;
    int has_lower_case = 0;
    int has_number = 0;
    int has_symbol = 0;

    for (int i = 0; i < password_length; i++)
    {
        if (isupper(password[i]))
        {
            has_upper_case = 1;
        }
        else if (islower(password[i]))
        {
            has_lower_case = 1;
        }
        else if (isdigit(password[i]))
        {
            has_number = 1;
        }
        else if (ispunct(password[i]))
        {
            has_symbol = 1;
        }
    }

    if (password_length < 8)
    {
        return WEAK;
    }
    else if (has_upper_case && has_lower_case && has_number)
    {
        return STRONG;
    }
    else if (has_upper_case || has_lower_case || has_number)
    {
        return MODERATE;
    }
    else
    {
        return VERY_STRONG;
    }
}

int main()
{
    char password[MAX_PASSWORD_LENGTH];
    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    password_strength_t strength = check_password_strength(password);

    switch (strength)
    {
        case WEAK:
            printf("Your password is weak. Please choose a stronger password.\n");
            break;
        case MODERATE:
            printf("Your password is moderate. It could be improved.\n");
            break;
        case STRONG:
            printf("Your password is strong. It meets all the recommended criteria.\n");
            break;
        case VERY_STRONG:
            printf("Your password is very strong. It is highly unlikely to be cracked.\n");
            break;
    }

    return 0;
}