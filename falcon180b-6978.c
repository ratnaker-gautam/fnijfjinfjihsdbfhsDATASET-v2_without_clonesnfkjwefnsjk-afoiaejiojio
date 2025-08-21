//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: curious
#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 32

bool is_valid_password(const char* password)
{
    size_t length = strlen(password);

    if (length < MIN_LENGTH || length > MAX_LENGTH)
    {
        printf("Error: Password must be between %d and %d characters long.\n", MIN_LENGTH, MAX_LENGTH);
        return false;
    }

    bool has_uppercase = false;
    bool has_lowercase = false;
    bool has_number = false;
    bool has_special = false;

    for (size_t i = 0; i < length; i++)
    {
        char c = tolower(password[i]);

        if (isalpha(c))
        {
            if (isupper(c))
            {
                has_uppercase = true;
            }
            else
            {
                has_lowercase = true;
            }
        }
        else if (isdigit(c))
        {
            has_number = true;
        }
        else
        {
            has_special = true;
        }
    }

    if (!has_uppercase ||!has_lowercase ||!has_number ||!has_special)
    {
        printf("Error: Password must contain at least one uppercase letter, one lowercase letter, one number, and one special character.\n");
        return false;
    }

    return true;
}

int main()
{
    char password[MAX_LENGTH];

    printf("Enter a password: ");
    fgets(password, MAX_LENGTH, stdin);

    if (is_valid_password(password))
    {
        printf("Password is valid.\n");
    }

    return 0;
}