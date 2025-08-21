//Gemma-7B DATASET v1.0 Category: Word Count Tool ; Style: retro
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int words, lines, char_count = 0, i;
    char text[1000];

    printf("Welcome to the Retro Word Counter!\n");
    printf("Please paste your text below:\n");

    fgets(text, 1000, stdin);

    lines = count_lines(text);
    words = count_words(text);
    char_count = count_characters(text);

    printf("\nNumber of lines: %d\n", lines);
    printf("Number of words: %d\n", words);
    printf("Number of characters: %d\n", char_count);

    return 0;
}

int count_lines(char *text)
{
    int lines = 0;
    char *ptr = text;

    while (*ptr)
    {
        if (*ptr == '\n')
            lines++;
        ptr++;
    }

    return lines;
}

int count_words(char *text)
{
    int words = 0;
    char *ptr = text;

    while (*ptr)
    {
        if (*ptr == ' ' || *ptr == '\t' || *ptr == '\n')
            words++;
        ptr++;
    }

    return words;
}

int count_characters(char *text)
{
    int char_count = 0;
    char *ptr = text;

    while (*ptr)
    {
        char_count++;
        ptr++;
    }

    return char_count;
}