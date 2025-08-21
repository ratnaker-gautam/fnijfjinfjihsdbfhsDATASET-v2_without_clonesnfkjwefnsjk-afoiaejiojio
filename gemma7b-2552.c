//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: funny
#include <stdio.h>
#include <string.h>

int main()
{
    char input[1024] = "";
    int i = 0;

    printf("Enter a message, and I'll sanitize it to the point of oblivion: ");
    fgets(input, 1024, stdin);

    // Convert all letters to uppercase
    for (i = 0; input[i] != '\0'; i++)
    {
        input[i] = toupper(input[i]);
    }

    // Remove all punctuation
    for (i = 0; input[i] != '\0'; i++)
    {
        if (input[i] >= '!' && input[i] <= '/')
        {
            input[i] = ' ';
        }
    }

    // Replace all vowels with the letter 'A'
    for (i = 0; input[i] != '\0'; i++)
    {
        if (input[i] >= 'a' && input[i] <= 'e')
        {
            input[i] = 'A';
        }
    }

    // Remove all words longer than 5 letters
    char *word = strtok(input, " ");
    while (word)
    {
        if (strlen(word) > 5)
        {
            word = NULL;
        }
        else
        {
            printf("%s ", word);
        }
    }

    printf("\nYour sanitized message is: %s", input);

    return 0;
}