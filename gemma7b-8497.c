//Gemma-7B DATASET v1.0 Category: Word Count Tool ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

void count_words(char *str)
{
    int i = 0, word_count = 0, state = 0;
    char prev_char = '\0';

    while (str[i] != '\0')
    {
        switch (state)
        {
            case 0:
                if (str[i] == ' ' || str[i] == '\t' || str[i] == '\n')
                {
                    state = 1;
                }
                else
                {
                    prev_char = str[i];
                    state = 2;
                }
                break;
            case 1:
                if (str[i] != ' ' && str[i] != '\t' && str[i] != '\n')
                {
                    state = 2;
                    word_count++;
                }
                break;
            case 2:
                if (str[i] == ' ' || str[i] == '\t' || str[i] == '\n')
                {
                    state = 0;
                }
                else
                {
                    prev_char = str[i];
                    state = 2;
                }
                break;
        }
        i++;
    }

    printf("Word count: %d\n", word_count);
}

int main()
{
    char str[] = "This is a sentence with many words.";

    count_words(str);

    return 0;
}