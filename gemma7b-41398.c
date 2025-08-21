//Gemma-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: excited
#include <stdio.h>
#include <stdlib.h>

void main()
{
    system("clear");
    printf("Let's paint ASCII art, baby!\n");
    printf("Please enter a word: ");
    char word[20];
    scanf("%s", word);

    int length = strlen(word);
    int i, j;

    // Allocate memory for the ASCII art
    char *art = (char *)malloc((length + 1) * 20);

    // Create the ASCII art
    for (i = 0; i < length + 1; i++)
    {
        for (j = 0; j < 20; j++)
        {
            if (i == 0 || i == length)
            {
                art[j] = '=';
            }
            else if (j == 0)
            {
                art[j] = '|';
            }
            else if (word[i - 1] != '\0')
            {
                art[j] = word[i - 1];
            }
            else
            {
                art[j] = ' ';
            }
        }
        art[i * 20] = '\n';
    }

    // Print the ASCII art
    printf("%s", art);

    // Free the memory
    free(art);

    return 0;
}