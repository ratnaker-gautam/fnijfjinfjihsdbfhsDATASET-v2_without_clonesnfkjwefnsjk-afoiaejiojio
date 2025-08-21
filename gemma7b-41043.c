//Gemma-7B DATASET v1.0 Category: Word Count Tool ; Style: paranoid
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define MAX_WORDS 1024

int main()
{
    char word_list[MAX_WORDS][256];
    int word_count = 0;
    char input[256];

    system("/bin/clear");
    printf("Please provide a text: ");

    fgets(input, 256, stdin);

    // Paranoid word counting
    for (int i = 0; input[i] != '\0'; i++)
    {
        char word[256];
        int j = 0;

        // Break the text into words
        while (input[i] != ' ' && input[i] != '\t' && input[i] != '\n')
        {
            word[j] = input[i];
            j++;
            i++;
        }

        word[j] = '\0';

        // Check if the word is already in the list
        int found = 0;
        for (int k = 0; k < word_count; k++)
        {
            if (strcmp(word, word_list[k]) == 0)
            {
                found = 1;
            }
        }

        // If the word is not in the list, add it to the list and increment the word count
        if (!found)
        {
            strcpy(word_list[word_count], word);
            word_count++;
        }
    }

    printf("Word count: %d\n", word_count);

    return 0;
}