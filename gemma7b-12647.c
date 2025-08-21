//Gemma-7B DATASET v1.0 Category: Spell checking ; Style: calm
#include <stdio.h>
#include <string.h>

#define MAX_WORDS 10

int main()
{
    char words[MAX_WORDS][20];
    int i, j, word_count = 0, flag = 0;

    printf("Enter words (separated by commas): ");

    // Get the words from the user
    char input[200];
    scanf("%[^\n]%*c", input);

    // Split the words into individual words
    char *word = strtok(input, ",");

    // Store the words in the array
    while (word)
    {
        strcpy(words[word_count], word);
        word_count++;
        word = strtok(NULL, ",");
    }

    // Check if the word is in the dictionary
    for (i = 0; i < word_count; i++)
    {
        for (j = 0; j < MAX_WORDS; j++)
        {
            if (strcmp(words[i], words[j]) == 0)
            {
                flag = 1;
                break;
            }
        }
    }

    // Print the result
    if (flag)
    {
        printf("Word found in the dictionary.\n");
    }
    else
    {
        printf("Word not found in the dictionary.\n");
    }

    return 0;
}