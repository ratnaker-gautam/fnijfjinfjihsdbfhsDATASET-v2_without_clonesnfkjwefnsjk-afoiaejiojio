//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PASSWORD_MIN_LENGTH 8

int main()
{
    char password[PASSWORD_MIN_LENGTH];

    printf("Enter a password: ");
    fgets(password, PASSWORD_MIN_LENGTH, stdin);

    // Check if the password meets the minimum length requirement
    if (strlen(password) < PASSWORD_MIN_LENGTH)
    {
        printf("Error: Password must be at least %d characters long.\n", PASSWORD_MIN_LENGTH);
        exit(1);
    }

    // Check if the password contains any special characters
    for (int i = 0; i < strlen(password); i++)
    {
        if (!isalnum(password[i]))
        {
            printf("Error: Password may not contain special characters.\n");
            exit(1);
        }
    }

    // Check if the password contains any repeated characters
    for (int i = 0; i < strlen(password); i++)
    {
        int count = 0;
        for (int j = 0; j < strlen(password); j++)
        {
            if (password[i] == password[j])
            {
                count++;
            }
        }

        if (count > 1)
        {
            printf("Error: Password may not contain repeated characters.\n");
            exit(1);
        }
    }

    // The password meets all requirements
    printf("Password accepted.\n");

    return 0;
}