//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: peaceful
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 100

int is_password_strong(char *password);

int main()
{
    char password[MAX_LENGTH];
    int strength;

    printf("Enter a password: ");
    fgets(password, MAX_LENGTH, stdin);

    strength = is_password_strong(password);

    switch(strength)
    {
        case 0:
            printf("Password is too weak.\n");
            break;
        case 1:
            printf("Password is weak.\n");
            break;
        case 2:
            printf("Password is average.\n");
            break;
        case 3:
            printf("Password is strong.\n");
            break;
        case 4:
            printf("Password is very strong.\n");
            break;
    }

    return 0;
}

int is_password_strong(char *password)
{
    int length = strlen(password);
    int lowercase_count = 0;
    int uppercase_count = 0;
    int digit_count = 0;
    int special_count = 0;

    if(length < 8)
        return 0;

    for(int i=0; i<length; i++)
    {
        if(isalpha(password[i]))
        {
            if(islower(password[i]))
                lowercase_count++;
            else
                uppercase_count++;
        }
        else if(isdigit(password[i]))
            digit_count++;
        else
            special_count++;
    }

    if(lowercase_count == 0 || uppercase_count == 0 || digit_count == 0 || special_count == 0)
        return 0;

    if(length >= 12 && lowercase_count >= 2 && uppercase_count >= 2 && digit_count >= 2 && special_count >= 2)
        return 4;
    else if(length >= 12 && (lowercase_count >= 2 || uppercase_count >= 2 || digit_count >= 2 || special_count >= 2))
        return 3;
    else if(length >= 8 && lowercase_count >= 1 && uppercase_count >= 1 && digit_count >= 1 && special_count >= 1)
        return 2;
    else
        return 1;
}