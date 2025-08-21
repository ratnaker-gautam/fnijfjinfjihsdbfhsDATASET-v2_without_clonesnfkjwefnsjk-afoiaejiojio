//Gemma-7B DATASET v1.0 Category: Typing Speed Test ; Style: automated
#include <stdio.h>
#include <time.h>

int main()
{
    time_t start, end;
    int speed, words, characters;
    char text[1000];

    start = time(NULL);

    printf("Please paste the text you want to type below:\n");
    fgets(text, 1000, stdin);

    end = time(NULL);

    words = words_count(text);
    characters = characters_count(text);

    speed = (characters / (end - start)) * 60;

    printf("Your typing speed is: %d words per minute\n", speed);
    printf("Number of words: %d\n", words);
    printf("Number of characters: %d\n", characters);

    return 0;
}

int words_count(char *text)
{
    int words = 0;

    char *ptr = text;

    while (ptr)
    {
        if (*ptr == ' ' || *ptr == '\n' || *ptr == '\t')
        {
            words++;
        }

        ptr++;
    }

    return words;
}

int characters_count(char *text)
{
    int characters = 0;

    char *ptr = text;

    while (ptr)
    {
        if (*ptr)
        {
            characters++;
        }

        ptr++;
    }

    return characters;
}