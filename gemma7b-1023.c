//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: grateful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <locale.h>

int main()
{
    locale_t loc;
    char str[1000];

    printf("Enter a sentence: ");
    fgets(str, 1000, stdin);

    loc = setlocale(LC_ALL, "");
    setlocale(LC_NUMERIC, "en_US.UTF-8");
    setlocale(LC_MONETARY, "en_US.UTF-8");
    setlocale(LC_TIME, "en_US.UTF-8");

    char sentiment[20] = "";
    int i = 0;
    int pos = 0;
    int neg = 0;

    for (i = 0; str[i] != '\0'; i++)
    {
        if (str[i] >= 'a' && str[i] <= 'z')
        {
            sentiment[pos] = str[i];
            pos++;
        }
        else if (str[i] >= 'A' && str[i] <= 'Z')
        {
            sentiment[pos] = str[i];
            pos++;
        }
    }

    for (i = 0; sentiment[i] != '\0'; i++)
    {
        if (sentiment[i] == 'a' || sentiment[i] == 'e' || sentiment[i] == 'i' || sentiment[i] == 'o' || sentiment[i] == 'u')
        {
            neg++;
        }
        else if (sentiment[i] == 'A' || sentiment[i] == 'E' || sentiment[i] == 'I' || sentiment[i] == 'O' || sentiment[i] == 'U')
        {
            pos++;
        }
    }

    if (pos > neg)
    {
        printf("Your sentence is positive.\n");
    }
    else
    {
        printf("Your sentence is negative.\n");
    }

    return 0;
}