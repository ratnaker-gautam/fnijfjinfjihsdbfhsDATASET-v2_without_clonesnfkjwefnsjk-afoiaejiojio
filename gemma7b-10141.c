//Gemma-7B DATASET v1.0 Category: Spell checking ; Style: Linus Torvalds
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 1024

int main()
{
    char word[MAX_WORD_LENGTH];

    printf("Enter a word: ");
    fgets(word, MAX_WORD_LENGTH, stdin);

    // Normalize the word
    word[strcspn(word, "\n")] = '\0';
    word[strcspn(word, "")] = '\0';

    // Check if the word is valid
    if (strlen(word) > 0)
    {
        // Check for uppercase letters
        for (int i = 0; i < strlen(word); i++)
        {
            if (isupper(word[i]))
            {
                word[i] = tolower(word[i]);
            }
        }

        // Check for common spelling errors
        char *errors[] = {"there", "their", "they're", "there", "your", "you're"};
        for (int i = 0; i < 6; i++)
        {
            if (strcmp(word, errors[i]) == 0)
            {
                printf("Error: word '%s' is spelled incorrectly. Should be '%s'.\n", word, errors[i]);
                break;
            }
        }

        // If no errors, print the word
        printf("Word: %s\n", word);
    }
    else
    {
        printf("Error: invalid word.\n");
    }

    return 0;
}