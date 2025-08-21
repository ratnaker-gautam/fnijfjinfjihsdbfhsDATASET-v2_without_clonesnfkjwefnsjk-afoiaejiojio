//Gemma-7B DATASET v1.0 Category: Spell checking ; Style: shocked
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_LENGTH 20

int main()
{
    char word[MAX_WORD_LENGTH];
    char *word_ptr = word;

    printf("Shocked Spell Checking Program!\n");
    printf("Enter a word: ");

    // Get the word from the user
    fgets(word, MAX_WORD_LENGTH, stdin);

    // Check if the word is in the dictionary
    int is_word_valid = check_word(word);

    // Print the result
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

int check_word(char *word)
{
    // Create an array of valid words
    char *valid_words[] = {"apple", "banana", "orange", "grape", "apricot"};

    // Iterate over the array of valid words
    for (int i = 0; i < 5; i++)
    {
        // Compare the user's word to the valid word
        if (strcmp(word, valid_words[i]) == 0)
        {
            return 1;
        }
    }

    // The word is not valid
    return 0;
}