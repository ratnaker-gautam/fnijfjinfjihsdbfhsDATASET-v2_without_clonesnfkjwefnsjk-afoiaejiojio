//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <time.h>

int main()
{
    system("/bin/clear");
    char password[128];

    printf("Enter password: ");
    fgets(password, 128, stdin);

    int strength = 0;

    for (int i = 0; i < 128; i++)
    {
        if (password[i] >= 'a' && password[i] <= 'z')
            strength++;
        else if (password[i] >= 'A' && password[i] <= 'Z')
            strength++;
        else if (password[i] >= '0' && password[i] <= '9')
            strength++;
        else if (password[i] == '$' || password[i] == '#')
            strength++;
    }

    switch (strength)
    {
        case 0:
            printf("Your password is too weak. Please use a longer and more complex password.\n");
            break;
        case 1:
            printf("Your password is weak. Please use a longer and more complex password.\n");
            break;
        case 2:
            printf("Your password is moderately strong. However, it could be improved.\n");
            break;
        case 3:
            printf("Your password is strong. It meets all of the recommended criteria.\n");
            break;
        case 4:
            printf("Your password is very strong. It is highly unlikely to be cracked.\n");
            break;
    }

    return 0;
}