//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: medieval
#include <stdio.h>
#include <string.h>

int main()
{
    char password[100];
    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';
    
    int length = strlen(password);
    int lower = 0;
    int upper = 0;
    int digit = 0;
    int special = 0;
    
    for (int i = 0; i < length; i++)
    {
        if (isalpha(password[i]))
        {
            if (islower(password[i]))
            {
                lower++;
            }
            else
            {
                upper++;
            }
        }
        else if (isdigit(password[i]))
        {
            digit++;
        }
        else if (password[i] == '$' || password[i] == '@' || password[i] == '#' || password[i] == '&' || password[i] == '%')
        {
            special++;
        }
    }
    
    if (length < 8)
    {
        printf("Password too short.\n");
    }
    else if (!lower &&!upper &&!digit &&!special)
    {
        printf("Password is not strong.\n");
    }
    else if (lower < 2)
    {
        printf("Password is weak.\n");
    }
    else if (upper < 2)
    {
        printf("Password is weak.\n");
    }
    else if (digit < 2)
    {
        printf("Password is weak.\n");
    }
    else if (special < 2)
    {
        printf("Password is weak.\n");
    }
    else
    {
        printf("Password is strong.\n");
    }
    
    return 0;
}