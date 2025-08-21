//Gemma-7B DATASET v1.0 Category: Word Frequency Counter ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 1000

void inv_word_freq(char *str)
{
    int i, j, k, count = 0, vocab[MAX] = {0};
    char word[MAX], tmp[MAX];
    FILE *fp;

    fp = fopen("word_list.txt", "w");
    fprintf(fp, "%s", str);

    fclose(fp);

    str = strcpy(word, str);
    str = strcpy(tmp, str);

    for (i = 0; i < MAX; i++)
    {
        for (j = 0; j < MAX; j++)
        {
            if (word[i] == tmp[j])
            {
                vocab[i] += 1;
            }
        }
    }

    for (k = 0; k < MAX; k++)
    {
        if (vocab[k] > 0)
        {
            fprintf(fp, "%s: %d\n", word[k], vocab[k]);
        }
    }

    fclose(fp);
}

int main()
{
    char str[] = "The quick brown fox jumps over the lazy dog.";

    inv_word_freq(str);

    return 0;
}