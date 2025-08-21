//Code Llama-13B DATASET v1.0 Category: Password Strength Checker ; Style: expert-level
/*
 * C Password Strength Checker
 *
 * This program checks the strength of a password using various criteria
 * such as length, uppercase, lowercase, special characters, and numbers.
 *
 * Author: [Your Name]
 * Date: [Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LEN 64
#define MAX_SPECIAL_CHARS 10

// Function prototypes
int check_password_length(char *password);
int check_password_uppercase(char *password);
int check_password_lowercase(char *password);
int check_password_special_chars(char *password);
int check_password_numbers(char *password);

// Main function
int main()
{
    char password[MAX_PASSWORD_LEN];
    int password_length, uppercase, lowercase, special_chars, numbers;

    // Get password from user
    printf("Enter password: ");
    fgets(password, MAX_PASSWORD_LEN, stdin);

    // Check password length
    password_length = check_password_length(password);

    // Check password for uppercase letters
    uppercase = check_password_uppercase(password);

    // Check password for lowercase letters
    lowercase = check_password_lowercase(password);

    // Check password for special characters
    special_chars = check_password_special_chars(password);

    // Check password for numbers
    numbers = check_password_numbers(password);

    // Print password strength
    printf("Password strength: %d%%\n", (password_length + uppercase + lowercase + special_chars + numbers) * 25);

    return 0;
}

// Function definitions
int check_password_length(char *password)
{
    int length = strlen(password);

    if (length >= 8)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

int check_password_uppercase(char *password)
{
    int uppercase = 0;

    for (int i = 0; i < strlen(password); i++)
    {
        if (isupper(password[i]))
        {
            uppercase++;
        }
    }

    if (uppercase >= 1)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

int check_password_lowercase(char *password)
{
    int lowercase = 0;

    for (int i = 0; i < strlen(password); i++)
    {
        if (islower(password[i]))
        {
            lowercase++;
        }
    }

    if (lowercase >= 1)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

int check_password_special_chars(char *password)
{
    int special_chars = 0;

    for (int i = 0; i < strlen(password); i++)
    {
        if (isalpha(password[i]) == 0)
        {
            special_chars++;
        }
    }

    if (special_chars >= 1)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

int check_password_numbers(char *password)
{
    int numbers = 0;

    for (int i = 0; i < strlen(password); i++)
    {
        if (isdigit(password[i]))
        {
            numbers++;
        }
    }

    if (numbers >= 1)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}