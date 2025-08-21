//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: energetic
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 100

int main()
{
    char password[MAX_LENGTH+1];
    int length, i;

    printf("Enter password: ");
    fgets(password, MAX_LENGTH+1, stdin);
    length = strlen(password);

    if(length < 8)
    {
        printf("Password is too short.\n");
        return 0;
    }

    for(i=0; i<length; i++)
    {
        if(!isalpha(password[i]))
        {
            printf("Password contains invalid character.\n");
            return 0;
        }
    }

    int has_uppercase = 0, has_lowercase = 0, has_digit = 0;

    for(i=0; i<length; i++)
    {
        if(isupper(password[i]))
        {
            has_uppercase = 1;
        }
        else if(islower(password[i]))
        {
            has_lowercase = 1;
        }
        else if(isdigit(password[i]))
        {
            has_digit = 1;
        }
    }

    if(!has_uppercase ||!has_lowercase ||!has_digit)
    {
        printf("Password is not strong enough.\n");
        return 0;
    }

    printf("Password is strong.\n");
    return 0;
}