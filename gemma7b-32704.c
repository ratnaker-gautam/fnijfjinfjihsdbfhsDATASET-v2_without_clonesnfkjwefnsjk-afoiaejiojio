//Gemma-7B DATASET v1.0 Category: Memory Game ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 10
#define MAX_LETTERS 5

typedef struct Word
{
    char letters[MAX_LETTERS];
    int used;
} Word;

Word words[MAX_WORDS];

void initialize_words()
{
    for (int i = 0; i < MAX_WORDS; i++)
    {
        words[i].used = 0;
    }
}

void generate_word()
{
    int random_index = rand() % MAX_WORDS;
    Word* word = &words[random_index];
    word->used = 1;

    for (int i = 0; i < MAX_LETTERS; i++)
    {
        word->letters[i] = 'a' + rand() % MAX_LETTERS;
    }
}

int main()
{
    initialize_words();

    for (int round = 0; round < 5; round++)
    {
        generate_word();

        printf("Round %d: ", round + 1);
        for (int i = 0; i < MAX_LETTERS; i++)
        {
            printf("%c ", words[0].letters[i]);
        }
        printf("\n");
    }

    return 0;
}