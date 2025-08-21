//Gemma-7B DATASET v1.0 Category: Text Summarizer ; Style: single-threaded
#include <stdio.h>
#include <string.h>

int main()
{
    char text[1000];
    char summary[500];
    int i, j, k, l, n, count = 0, max_count = 0;

    printf("Enter text: ");
    scanf("%[^\n]%*c", text);

    n = strlen(text);

    // Calculate the number of sentences in the text
    for (i = 0; i < n; i++)
    {
        if (text[i] == '.' || text[i] == '!' || text[i] == '?')
        {
            count++;
        }
    }

    // Calculate the maximum number of words in a sentence
    for (i = 0; i < count; i++)
    {
        l = 0;
        for (j = 0; text[j] != '.' && text[j] != '!' && text[j] != '?'; j++)
        {
            if (text[j] == ' ')
            {
                l++;
            }
        }
        if (l > max_count)
        {
            max_count = l;
        }
    }

    // Summarize the text
    k = 0;
    for (i = 0; i < n; i++)
    {
        if (text[i] != ' ' && text[i] != '.' && text[i] != '!' && text[i] != '?')
        {
            summary[k] = text[i];
            k++;
        }
    }

    // Print the summary
    printf("Summary: \n");
    printf("%s", summary);

    return 0;
}