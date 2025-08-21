//Gemma-7B DATASET v1.0 Category: Typing Speed Test ; Style: ultraprecise
#include <stdio.h>
#include <time.h>

#define MAX_WORDS 100

typedef struct Word
{
    char word[20];
    int frequency;
} Word;

Word words[MAX_WORDS];

int main()
{
    int i, j, k, words_count = 0;
    char input[20];
    clock_t start, end;

    words_count = readWords(words);

    start = clock();
    typeWords(words_count, input);
    end = clock();

    printf("Time taken: %.2lf seconds\n", (double)(end - start) / CLOCKS_PER_SEC);

    return 0;
}

int readWords(Word *words)
{
    int i = 0;
    char word[20];

    FILE *fp = fopen("words.txt", "r");

    if (fp)
    {
        while (fscanf(fp, "%s", word) != EOF)
        {
            strcpy(words[i].word, word);
            words[i].frequency = 0;
            i++;
        }

        fclose(fp);
    }

    return i;
}

void typeWords(int words_count, char *input)
{
    int i = 0;

    for (i = 0; i < words_count; i++)
    {
        printf("%s ", words[i].word);
    }

    printf("\n");

    gets(input);
}