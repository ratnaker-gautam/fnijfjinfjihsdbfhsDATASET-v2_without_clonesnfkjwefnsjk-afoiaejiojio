//Gemma-7B DATASET v1.0 Category: Spell checking ; Style: ultraprecise
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_LENGTH 255

int main()
{
    char word[MAX_WORD_LENGTH];
    int i = 0;
    int word_length = 0;
    int is_word_valid = 0;

    printf("Enter a word: ");

    // Get the word from the user
    word[0] = getchar();
    word[1] = getchar();

    // Calculate the length of the word
    while (word[i] != '\0')
    {
        i++;
        word_length++;
    }

    // Check if the word is valid
    if (word_length >= 3 && word_length <= MAX_WORD_LENGTH)
    {
        for (i = 0; i < word_length; i++)
        {
            // Check if the character is alphabetical
            if ((word[i] >= 'a' && word[i] <= 'z') || (word[i] >= 'A' && word[i] <= 'Z'))
            {
                is_word_valid = 1;
            }
            else
            {
                is_word_valid = 0;
            }
        }

        // Check if the word is a palindrome
        if (is_word_valid && word_length % 2 == 0)
        {
            int is_palindrome = 1;

            for (i = 0; i < word_length / 2; i++)
            {
                if (word[i] != word[word_length - 1 - i])
                {
                    is_palindrome = 0;
                }
            }

            // Print the results
            if (is_palindrome)
            {
                printf("The word is a palindrome.\n");
            }
            else
            {
                printf("The word is not a palindrome.\n");
            }
        }
        else
        {
            printf("The word is not valid.\n");
        }
    }
    else
    {
        printf("The word is too short or too long.\n");
    }

    return 0;
}