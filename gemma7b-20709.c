//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: lively
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PASS_LEN 255

void passwordStrength(char *pass)
{
    int strength = 0;
    int min_len = 0;
    int has_upper = 0;
    int has_num = 0;
    int has_symbol = 0;

    if (strlen(pass) < 8)
    {
        min_len = 8 - strlen(pass);
        printf("Password must be at least %d characters long.\n", min_len);
    }

    for (int i = 0; i < strlen(pass); i++)
    {
        if (pass[i] >= 'A' && pass[i] <= 'Z')
            has_upper = 1;
        else if (pass[i] >= 'a' && pass[i] <= 'z')
            has_upper = 1;
        else if (pass[i] >= '0' && pass[i] <= '9')
            has_num = 1;
        else if (pass[i] >= '!' && pass[i] <= '~')
            has_symbol = 1;
    }

    if (has_upper && has_num && has_symbol)
        strength = 3;
    else if (has_upper || has_num || has_symbol)
        strength = 2;
    else
        strength = 1;

    switch (strength)
    {
        case 3:
            printf("Password strength: Strong\n");
            break;
        case 2:
            printf("Password strength: Moderate\n");
            break;
        case 1:
            printf("Password strength: Weak\n");
            break;
    }
}

int main()
{
    char pass[MAX_PASS_LEN];

    printf("Enter your password: ");
    scanf("%s", pass);

    passwordStrength(pass);

    return 0;
}