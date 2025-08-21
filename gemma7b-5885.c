//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: Cryptic
#include <stdio.h>
#include <string.h>

int main()
{
    char str[1024] = "";
    int i = 0;
    FILE *fp = fopen("ham_spam.txt", "r");
    if (fp == NULL)
    {
        return -1;
    }

    while (!feof(fp))
    {
        char ch = fgetc(fp);
        if (ch != '\n')
        {
            str[i] = ch;
            i++;
        }
    }

    fclose(fp);

    str[i] = '\0';

    // Spam detection algorithm

    int score = 0;
    if (strstr(str, "Free") != NULL)
    {
        score++;
    }
    if (strstr(str, "Offer") != NULL)
    {
        score++;
    }
    if (strstr(str, "Guarantee") != NULL)
    {
        score++;
    }
    if (strstr(str, "Lottery") != NULL)
    {
        score++;
    }

    if (score >= 3)
    {
        printf("Spam!");
    }
    else
    {
        printf("Not spam.");
    }

    return 0;
}