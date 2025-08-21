//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: ultraprecise
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    char password[256];
    int i, score = 0, min_length = 8, max_length = 16, valid_chars = 0, special_chars = 0, numbers = 0, upper_case = 0;

    printf("Enter your password: ");
    fgets(password, 256, stdin);

    // Password length validation
    if (strlen(password) < min_length || strlen(password) > max_length)
    {
        printf("Error: Password must be between %d and %d characters long.\n", min_length, max_length);
        exit(1);
    }

    // Character validation
    for (i = 0; password[i] != '\0'; i++)
    {
        if (isalnum(password[i]))
        {
            valid_chars++;
        }
        else if (isupper(password[i]))
        {
            upper_case++;
        }
        else if (islower(password[i]))
        {
            upper_case++;
        }
        else if (isdigit(password[i]))
        {
            numbers++;
        }
        else if (special_chars)
        {
            special_chars++;
        }
    }

    // Scoring
    if (valid_chars > 0)
    {
        score++;
    }
    if (upper_case > 0)
    {
        score++;
    }
    if (numbers > 0)
    {
        score++;
    }
    if (special_chars > 0)
    {
        score++;
    }

    // Password strength display
    printf("Password Strength:\n");
    switch (score)
    {
        case 0:
            printf("Weak\n");
            break;
        case 1:
            printf("Fair\n");
            break;
        case 2:
            printf("Good\n");
            break;
        case 3:
            printf("Strong\n");
            break;
        case 4:
            printf("Excellent\n");
            break;
    }

    return 0;
}