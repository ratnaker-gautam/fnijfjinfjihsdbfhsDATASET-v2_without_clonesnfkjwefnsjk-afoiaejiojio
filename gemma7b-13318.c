//Gemma-7B DATASET v1.0 Category: Spell checking ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>

int main()
{
    char str1[] = "Romeo and Juliet";
    char str2[] = "Tybalt and Mercutio";
    char str3[] = "A Midsummer Night's Dream";

    // Function to check if a word is in a list of words
    int word_check(char *word, char **list, int list_size)
    {
        for (int i = 0; i < list_size; i++)
        {
            if (strcmp(word, list[i]) == 0)
            {
                return 1;
            }
        }

        return 0;
    }

    // Check if the word "Romeo" is in the list of words
    int is_romeo_in_list(char **list, int list_size)
    {
        return word_check("Romeo", list, list_size);
    }

    // Check if the word "Tybalt" is in the list of words
    int is_tybalt_in_list(char **list, int list_size)
    {
        return word_check("Tybalt", list, list_size);
    }

    // Check if the word "Midsummer Night's Dream" is in the list of words
    int is_dream_in_list(char **list, int list_size)
    {
        return word_check("Midsummer Night's Dream", list, list_size);
    }

    // Print the results
    if (is_romeo_in_list(str1, 3))
    {
        printf("Romeo is in str1.\n");
    }

    if (is_tybalt_in_list(str2, 3))
    {
        printf("Tybalt is in str2.\n");
    }

    if (is_dream_in_list(str3, 3))
    {
        printf("Midsummer Night's Dream is in str3.\n");
    }

    return 0;
}