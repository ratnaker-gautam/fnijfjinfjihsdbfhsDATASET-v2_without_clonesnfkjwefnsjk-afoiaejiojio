//Gemma-7B DATASET v1.0 Category: Ebook reader ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>

int main()
{
    char text[1000] = "The adventure began in the quaint village of Crickley Hall, where the enigmatic Mr. Sherlock Holmes, accompanied by his trusted companion, Mr. Watson, was summoned to investigate a mysterious case.";

    // Inspect the text for clues
    char *word = strtok(text, " ");
    while (word)
    {
        // Check if the word is a noun
        if (isNoun(word))
        {
            // Print the noun
            printf("%s ", word);
        }
        word = strtok(NULL, " ");
    }

    // Print a summary of the nouns
    printf("\nThe following nouns were found in the text:");
    printf("\n%s", text);

    return 0;
}

int isNoun(char *word)
{
    // Check if the word is a proper noun
    if (isProperNoun(word))
    {
        return 1;
    }
    // Check if the word is a common noun
    else if (isCommonNoun(word))
    {
        return 1;
    }
    return 0;
}

int isProperNoun(char *word)
{
    // Check if the word is capitalized
    if (word[0] >= 'A' && word[0] <= 'Z')
    {
        return 1;
    }
    return 0;
}

int isCommonNoun(char *word)
{
    // Check if the word is a common noun
    if (word[0] >= 'a' && word[0] <= 'z')
    {
        return 1;
    }
    return 0;
}