//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: ultraprecise
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 1024

int main()
{
    char password[MAX_PASSWORD_LENGTH];
    int length = 0;
    int uppercase_count = 0;
    int lowercase_count = 0;
    int number_count = 0;
    int special_character_count = 0;

    printf("Enter your password: ");
    if (fgets(password, MAX_PASSWORD_LENGTH, stdin) == NULL)
    {
        printf("Error: Password too long.\n");
        return 1;
    }

    length = strlen(password);

    for (int i = 0; i < length; i++)
    {
        char c = tolower(password[i]);
        if (isalpha(c))
        {
            if (isupper(c))
            {
                uppercase_count++;
            }
            else
            {
                lowercase_count++;
            }
        }
        else if (isdigit(c))
        {
            number_count++;
        }
        else
        {
            special_character_count++;
        }
    }

    int score = 0;
    if (length >= 8)
    {
        score += 1;
    }
    if (length >= 12)
    {
        score += 1;
    }
    if (length >= 16)
    {
        score += 1;
    }

    if (uppercase_count > 0)
    {
        score += 1;
    }
    if (lowercase_count > 0)
    {
        score += 1;
    }
    if (number_count > 0)
    {
        score += 1;
    }
    if (special_character_count > 0)
    {
        score += 1;
    }

    printf("Password strength score: %d\n", score);

    return 0;
}