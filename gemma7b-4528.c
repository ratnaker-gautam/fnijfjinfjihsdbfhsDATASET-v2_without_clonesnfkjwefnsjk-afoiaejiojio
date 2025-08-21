//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: peaceful
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define MAX_PASSWORD_LENGTH 255

int main()
{
    char password[MAX_PASSWORD_LENGTH];
    int password_length;
    int strength;

    printf("Please enter your password: ");
    scanf("%s", password);
    password_length = strlen(password);

    strength = check_password_strength(password, password_length);

    switch (strength)
    {
        case 0:
            printf("Password is too weak, please try again.\n");
            break;
        case 1:
            printf("Password is weak, but can be improved.\n");
            break;
        case 2:
            printf("Password is moderate, but could be stronger.\n");
            break;
        case 3:
            printf("Password is strong, but could be even stronger.\n");
            break;
        case 4:
            printf("Password is very strong, good job!\n");
            break;
    }

    return 0;
}

int check_password_strength(char *password, int password_length)
{
    int strength = 0;
    int has_upper = 0;
    int has_lower = 0;
    int has_number = 0;
    int has_symbol = 0;

    for (int i = 0; i < password_length; i++)
    {
        if (isupper(password[i]))
            has_upper = 1;
        else if (islower(password[i]))
            has_lower = 1;
        else if (isdigit(password[i]))
            has_number = 1;
        else if (ispunct(password[i]))
            has_symbol = 1;
    }

    if (has_upper && has_lower && has_number && has_symbol)
        strength = 4;
    else if (has_upper || has_lower || has_number || has_symbol)
        strength = 3;
    else if (password_length >= 8)
        strength = 2;
    else
        strength = 0;

    return strength;
}