//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: cheerful
#include <stdio.h>
#include <string.h>

#define MAX_PASSWORD_LENGTH 255

int main()
{
    char password[MAX_PASSWORD_LENGTH];
    int password_length;

    printf("Hey, traveler, welcome to the password strength checker!\n");
    printf("Please enter your desired password: ");

    // Get the password from the user
    password_length = getpass(password, MAX_PASSWORD_LENGTH);

    // Check if the password meets the minimum requirements
    int strength = check_password_strength(password, password_length);

    // Display the password strength
    switch (strength)
    {
        case 0:
            printf("Oops, your password is too weak! Try again.\n");
            break;
        case 1:
            printf("Hmm... your password is a bit weak. Could you make it longer or add some special characters?\n");
            break;
        case 2:
            printf("Good job! Your password is strong.\n");
            break;
        case 3:
            printf("Excellent! Your password is very strong.\n");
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

    // Check for uppercase letters
    for (int i = 0; i < password_length; i++)
    {
        if (password[i] >= 'A' && password[i] <= 'Z')
        {
            has_upper = 1;
        }
    }

    // Check for lowercase letters
    for (int i = 0; i < password_length; i++)
    {
        if (password[i] >= 'a' && password[i] <= 'z')
        {
            has_lower = 1;
        }
    }

    // Check for numbers
    for (int i = 0; i < password_length; i++)
    {
        if (password[i] >= '0' && password[i] <= '9')
        {
            has_number = 1;
        }
    }

    // Check for symbols
    for (int i = 0; i < password_length; i++)
    {
        if (password[i] >= '!' && password[i] <= '~')
        {
            has_symbol = 1;
        }
    }

    // Calculate the password strength
    strength = has_upper + has_lower + has_number + has_symbol;

    return strength;
}