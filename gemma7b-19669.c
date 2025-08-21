//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: enthusiastic
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>

#define MAX_PASSWD_LENGTH 255

int main()
{
    char passwd[MAX_PASSWD_LENGTH];
    int password_length;

    printf("Welcome to the Crack-Proof Password Checker!\n");
    printf("Please enter your password: ");

    // Get the password from the user
    fgets(passwd, MAX_PASSWD_LENGTH, stdin);

    // Calculate the password length
    password_length = strlen(passwd);

    // Check if the password meets the minimum length requirement
    if (password_length < 8)
    {
        printf("Error: Password must be at least 8 characters long.\n");
        exit(1);
    }

    // Check if the password contains any special characters
    if (!containsSpecialCharacters(passwd))
    {
        printf("Error: Password must contain at least one special character.\n");
        exit(1);
    }

    // Check if the password contains any numbers
    if (!containsNumbers(passwd))
    {
        printf("Error: Password must contain at least one number.\n");
        exit(1);
    }

    // Check if the password contains any uppercase letters
    if (!containsUppercaseLetters(passwd))
    {
        printf("Error: Password must contain at least one uppercase letter.\n");
        exit(1);
    }

    // If all checks are successful, the password is strong
    printf("Your password is strong. You may proceed.\n");

    return 0;
}

int containsSpecialCharacters(char *passwd)
{
    char special_characters[] = "!@#$%^&*()_+-={}[]|\\:";

    for (int i = 0; i < strlen(passwd); i++)
    {
        for (int j = 0; j < strlen(special_characters); j++)
        {
            if (passwd[i] == special_characters[j])
            {
                return 1;
            }
        }
    }

    return 0;
}

int containsNumbers(char *passwd)
{
    char numbers[] = "0123456789";

    for (int i = 0; i < strlen(passwd); i++)
    {
        for (int j = 0; j < strlen(numbers); j++)
        {
            if (passwd[i] == numbers[j])
            {
                return 1;
            }
        }
    }

    return 0;
}

int containsUppercaseLetters(char *passwd)
{
    char uppercase_letters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

    for (int i = 0; i < strlen(passwd); i++)
    {
        for (int j = 0; j < strlen(uppercase_letters); j++)
        {
            if (passwd[i] == uppercase_letters[j])
            {
                return 1;
            }
        }
    }

    return 0;
}