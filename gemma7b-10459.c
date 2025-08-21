//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int strength(char *pwd)
{
    int i, len = strlen(pwd), score = 0;
    char ch;

    for (i = 0; i < len; i++)
    {
        ch = pwd[i];
        if (isupper(ch))
            score++;
        else if (islower(ch))
            score++;
        else if (isdigit(ch))
            score++;
        else if (ispunct(ch))
            score++;
    }

    if (len < 8)
        score--;
    else if (len < 16)
        score--;

    return score;
}

int main()
{
    char pwd[20];

    printf("Enter password: ");
    fgets(pwd, 20, stdin);

    int score = strength(pwd);

    switch (score)
    {
        case 5:
            printf("Strong password\n");
            break;
        case 4:
            printf("Good password\n");
            break;
        case 3:
            printf("Weak password\n");
            break;
        default:
            printf("Very weak password\n");
            break;
    }

    return 0;
}