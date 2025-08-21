//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int strength(char *pass)
{
    int len = strlen(pass);
    if (len < 8)
    {
        return 0;
    }
    else if (len >= 8 && len < 16)
    {
        return 1;
    }
    else if (len >= 16)
    {
        return 2;
    }

    int hasUpper = 0;
    for (int i = 0; i < len; i++)
    {
        if (pass[i] >= 'A' && pass[i] <= 'Z')
        {
            hasUpper = 1;
        }
    }

    int hasNum = 0;
    for (int i = 0; i < len; i++)
    {
        if (pass[i] >= '0' && pass[i] <= '9')
        {
            hasNum = 1;
        }
    }

    if (hasUpper && hasNum)
    {
        return 3;
    }
    else
    {
        return 0;
    }
}

int main()
{
    char *pass = "strong";
    int strength_score = strength(pass);

    switch (strength_score)
    {
        case 0:
            printf("Password is very weak.\n");
            break;
        case 1:
            printf("Password is weak.\n");
            break;
        case 2:
            printf("Password is strong.\n");
            break;
        case 3:
            printf("Password is very strong.\n");
            break;
    }

    return 0;
}