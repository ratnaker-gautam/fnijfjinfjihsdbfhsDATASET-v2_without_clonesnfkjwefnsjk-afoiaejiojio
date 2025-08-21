//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: paranoid
#include <stdio.h>
#include <ctype.h>
#include <string.h>

void password_strength_checker(char password[])
{
    int length = strlen(password);
    int uppercase = 0;
    int lowercase = 0;
    int digit = 0;
    int special = 0;

    for (int i = 0; i < length; i++)
    {
        if (isalpha(password[i]))
        {
            if (isupper(password[i]))
                uppercase++;
            else
                lowercase++;
        }
        else if (isdigit(password[i]))
            digit++;
        else if (isalnum(password[i]))
            special++;
    }

    if (length < 6)
        printf("Password length must be at least 6 characters.\n");
    else if (uppercase == 0)
        printf("Password must contain at least one uppercase letter.\n");
    else if (lowercase == 0)
        printf("Password must contain at least one lowercase letter.\n");
    else if (digit == 0)
        printf("Password must contain at least one digit.\n");
    else if (special == 0)
        printf("Password must contain at least one special character.\n");
    else
        printf("Password strength is good.\n");
}

int main()
{
    char password[100];
    printf("Enter password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';
    password_strength_checker(password);
    return 0;
}