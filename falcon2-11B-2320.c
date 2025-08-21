//Falcon2-11B DATASET v1.0 Category: Word Count Tool ; Style: unmistakable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    if (argc!= 2)
    {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL)
    {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    int lines = 0;
    int characters = 0;
    int words = 0;
    char buffer[256];

    while (fgets(buffer, sizeof(buffer), file))
    {
        lines++;
        characters += strlen(buffer);
        words += countWords(buffer);
    }

    fclose(file);

    printf("Number of lines: %d\n", lines);
    printf("Number of characters: %d\n", characters);
    printf("Number of words: %d\n", words);

    return 0;
}

int countWords(char *str)
{
    int count = 0;
    char *word = strtok(str, " \t\r\n");
    while (word!= NULL)
    {
        count++;
        word = strtok(NULL, " \t\r\n");
    }
    return count;
}