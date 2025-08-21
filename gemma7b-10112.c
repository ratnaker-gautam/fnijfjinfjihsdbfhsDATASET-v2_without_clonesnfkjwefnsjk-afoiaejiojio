//Gemma-7B DATASET v1.0 Category: Text processing ; Style: lively
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main()
{
    char text[] = "This is a sample text. It contains a lot of words and sentences. Some words are repeated several times. The text is also full of punctuation marks.";

    // Step 1: Split the text into words
    char *words = strtok(text, " ");

    // Step 2: Create a dictionary to store the words
    int word_count = 0;
    char **word_dict = malloc(sizeof(char *) * 100);
    word_dict[0] = NULL;

    // Step 3: Iterate over the words and add them to the dictionary
    while (words)
    {
        int i = 0;
        for (char **word = word_dict; *word != NULL; word++)
        {
            if (strcmp(words, *word) == 0)
            {
                i = 1;
                break;
            }
        }

        if (i == 0)
        {
            word_dict[word_count++] = strdup(words);
        }

        words = strtok(NULL, " ");
    }

    // Step 4: Print the words and their frequency
    for (int i = 0; word_dict[i] != NULL; i++)
    {
        int frequency = 0;
        for (char **word = word_dict; *word != NULL; word++)
        {
            if (strcmp(word_dict[i], *word) == 0)
            {
                frequency++;
            }
        }

        printf("%s: %d\n", word_dict[i], frequency);
    }

    free(word_dict);

    return 0;
}