//Gemma-7B DATASET v1.0 Category: Searching algorithm ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>

int main()
{
    char str1[] = "A deer hunter's tale";
    char str2[] = "The quick brown fox";
    char str3[] = "The old man and the sea";

    // Sherlock's Algorithm - Find the common word between two strings
    char *commonWord(char *str1, char *str2)
    {
        // Create a list of words in str1
        char *words1 = strtok(str1, " ");

        // Create a list of words in str2
        char *words2 = strtok(str2, " ");

        // Iterate over the words in str1
        for (char *word1 = words1; word1 != NULL; word1++)
        {
            // Iterate over the words in str2
            for (char *word2 = words2; word2 != NULL; word2++)
            {
                // If the word is the same, return it
                if (strcmp(word1, word2) == 0)
                {
                    return word1;
                }
            }
        }

        // If no common word is found, return NULL
        return NULL;
    }

    // Find the common word between str1 and str2
    char *commonWordResult = commonWord(str1, str2);

    // If a common word is found, print it
    if (commonWordResult)
    {
        printf("The common word between %s and %s is: %s\n", str1, str2, commonWordResult);
    }
    else
    {
        printf("No common word found.\n");
    }

    return 0;
}