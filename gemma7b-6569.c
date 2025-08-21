//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: mathematical
#include <stdio.h>
#include <string.h>

#define MAX_WORDS 100

int main()
{
    char text[MAX_WORDS] = "This text contains spam, but also contains legitimate content.";
    char words[MAX_WORDS][MAX_WORDS] = {};

    // Split the text into words
    char *word = strtok(text, " ");
    int i = 0;
    while (word)
    {
        strcpy(words[i++], word);
        word = strtok(NULL, " ");
    }

    // Calculate the word frequency
    int word_frequency[MAX_WORDS] = {};
    for (i = 0; i < MAX_WORDS; i++)
    {
        word_frequency[i] = 0;
        for (int j = 0; words[j][0] != '\0'; j++)
        {
            if (strcmp(words[j], words[i]) == 0)
            {
                word_frequency[i]++;
            }
        }
    }

    // Identify the spam words
    int spam_words[MAX_WORDS] = {};
    for (i = 0; i < MAX_WORDS; i++)
    {
        if (word_frequency[i] > 5)
        {
            spam_words[i] = 1;
        }
    }

    // Print the spam words
    for (i = 0; spam_words[i] != 0; i++)
    {
        printf("%s ", words[i]);
    }

    return 0;
}