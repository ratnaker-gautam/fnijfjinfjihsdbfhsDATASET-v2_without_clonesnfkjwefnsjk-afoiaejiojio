//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWD_LEN 255

int main()
{
    char passwd[MAX_PASSWD_LEN];
    int password_strength = 0;
    int i, j, flag = 0;

    printf("Enter a password: ");
    fgets(passwd, MAX_PASSWD_LEN, stdin);

    // Check for minimum length
    if (strlen(passwd) < 8)
    {
        printf("Password too short!\n");
        return 1;
    }

    // Check for uppercase letter
    for (i = 0; i < strlen(passwd); i++)
    {
        if (passwd[i] >= 'A' && passwd[i] <= 'Z')
        {
            password_strength++;
        }
    }

    // Check for lowercase letter
    for (i = 0; i < strlen(passwd); i++)
    {
        if (passwd[i] >= 'a' && passwd[i] <= 'z')
        {
            password_strength++;
        }
    }

    // Check for number
    for (i = 0; i < strlen(passwd); i++)
    {
        if (passwd[i] >= '0' && passwd[i] <= '9')
        {
            password_strength++;
        }
    }

    // Check for special character
    for (i = 0; i < strlen(passwd); i++)
    {
        if (passwd[i] >= '!' && passwd[i] <= '~')
        {
            password_strength++;
        }
    }

    // Check for duplicate characters
    for (i = 0; i < strlen(passwd); i++)
    {
        for (j = i + 1; j < strlen(passwd); j++)
        {
            if (passwd[i] == passwd[j])
            {
                flag = 1;
            }
        }
    }

    // Calculate strength
    if (password_strength >= 3)
    {
        password_strength = 4;
    }

    // Print strength
    switch (password_strength)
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