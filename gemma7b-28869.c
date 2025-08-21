//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: shocked
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_PASS_LEN 255

int main()
{
    char pass[MAX_PASS_LEN];
    int pass_len;

    system("/bin/clear");

    printf("Shock me with your password!\n");
    printf("-------------------------\n");
    printf("Enter a password: ");

    pass_len = getpass(pass);

    if (pass_len < 8)
    {
        printf("Your password is too short! At least 8 characters are required.\n");
    }
    else if (strcmp(pass, "qwerty") == 0)
    {
        printf("Your password is weak! Please use a stronger one.\n");
    }
    else if (hasUppercase(pass) && hasNumber(pass))
    {
        printf("Your password is good! It meets all the requirements.\n");
    }
    else
    {
        printf("Your password is unacceptable! It does not meet the requirements.\n");
    }

    printf("-------------------------\n");

    return 0;
}

int hasUppercase(char *pass)
{
    for (int i = 0; pass[i] != '\0'; i++)
    {
        if (pass[i] >= 'A' && pass[i] <= 'Z')
        {
            return 1;
        }
    }

    return 0;
}

int hasNumber(char *pass)
{
    for (int i = 0; pass[i] != '\0'; i++)
    {
        if (pass[i] >= '0' && pass[i] <= '9')
        {
            return 1;
        }
    }

    return 0;
}