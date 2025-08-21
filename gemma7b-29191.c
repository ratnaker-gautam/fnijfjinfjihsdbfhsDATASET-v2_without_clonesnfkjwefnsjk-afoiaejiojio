//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define PASSWORD_LENGTH 20

int main()
{
    char password[PASSWORD_LENGTH];
    int i, strength = 0, min_length = 10, max_repeat = 3;

    printf("Enter your password: ");
    scanf("%s", password);

    for (i = 0; i < PASSWORD_LENGTH; i++)
    {
        if (password[i] >= 'a' && password[i] <= 'z')
            strength++;
        else if (password[i] >= 'A' && password[i] <= 'Z')
            strength++;
        else if (password[i] >= '0' && password[i] <= '9')
            strength++;
        else if (password[i] == '$' || password[i] == '#' || password[i] == '%')
            strength++;
    }

    if (strlen(password) < min_length)
        strength--;
    if (max_repeat - count_repeats(password) > 0)
        strength--;

    switch (strength)
    {
        case 0:
            printf("Password is too weak. Please try again.\n");
            break;
        case 1:
            printf("Password is weak. Please try again.\n");
            break;
        case 2:
            printf("Password is moderate. It may be sufficient, but could be improved.\n");
            break;
        case 3:
            printf("Password is strong. It meets all the requirements.\n");
            break;
    }

    return 0;
}

int count_repeats(char *password)
{
    int i, count = 0;

    for (i = 0; password[i] != '\0'; i++)
    {
        int j = i;
        while (password[j] == password[i] && password[j] != '\0')
        {
            count++;
            j++;
        }
    }

    return count;
}