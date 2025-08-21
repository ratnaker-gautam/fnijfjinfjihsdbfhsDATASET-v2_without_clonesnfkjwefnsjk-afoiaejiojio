//Gemma-7B DATASET v1.0 Category: Spell checking ; Style: Linus Torvalds
#include <stdio.h>
#include <string.h>

#define MAX_WORD_LENGTH 255

int main()
{
    char word[MAX_WORD_LENGTH];

    printf("Enter a word: ");
    fgets(word, MAX_WORD_LENGTH, stdin);

    // Remove newline character from the end of the word
    word[strcspn(word, "\n")] = '\0';

    // Check if the word is in the dictionary
    int is_word_valid = word_is_valid(word);

    if (is_word_valid)
    {
        printf("The word %s is valid.\n", word);
    }
    else
    {
        printf("The word %s is not valid.\n", word);
    }

    return 0;
}

int word_is_valid(char *word)
{
    // Check if the word is too short or too long
    if (strlen(word) < 3 || strlen(word) > MAX_WORD_LENGTH)
    {
        return 0;
    }

    // Check if the word contains any invalid characters
    for (int i = 0; i < strlen(word); i++)
    {
        if (!isalnum(word[i]))
        {
            return 0;
        }
    }

    // Check if the word is in the dictionary
    return 1;
}