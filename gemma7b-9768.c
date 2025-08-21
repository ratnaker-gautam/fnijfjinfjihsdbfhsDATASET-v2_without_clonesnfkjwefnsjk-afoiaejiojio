//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX 100

void main()
{
    char str[MAX];
    int i, j, k, l, spam_count = 0, word_count = 0, flag = 0, frequency[MAX] = {0};
    float spam_probability = 0.0;

    printf("Enter the text: ");
    fgets(str, MAX, stdin);

    // Calculate the word count
    for (i = 0; str[i] != '\0'; i++)
    {
        if (str[i] == ' ')
        {
            word_count++;
        }
    }

    // Calculate the frequency of each word
    for (i = 0; str[i] != '\0'; i++)
    {
        for (j = 0; str[j] != '\0'; j++)
        {
            if (str[i] == str[j] && frequency[j] == 0)
            {
                frequency[j]++;
            }
        }
    }

    // Calculate the spam probability
    for (i = 0; i < word_count; i++)
    {
        if (frequency[i] > 5)
        {
            spam_count++;
        }
    }

    spam_probability = (float)spam_count / word_count;

    // Display the spam probability
    if (spam_probability > 0.5)
    {
        printf("The text is spam with a probability of %.2f.", spam_probability);
    }
    else
    {
        printf("The text is not spam.");
    }
}