//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

int main(int argc, char *argv[])
{
    FILE *fp;
    char ch;
    int words = 0, letters = 0, sentences = 0;
    int inword = 0;

    if(argc < 2)
    {
        printf("Usage:./wordcount filename\n");
        exit(1);
    }

    fp = fopen(argv[1], "r");

    if(fp == NULL)
    {
        printf("File not found!\n");
        exit(1);
    }

    while((ch = fgetc(fp))!= EOF)
    {
        if(isspace(ch))
        {
            if(inword)
            {
                words++;
                inword = 0;
            }
            else
            {
                sentences++;
            }
        }
        else
        {
            inword = 1;
            letters++;
        }
    }

    if(inword)
        words++;

    fclose(fp);

    printf("Total words: %d\n", words);
    printf("Total letters: %d\n", letters);
    printf("Total sentences: %d\n", sentences);

    return 0;
}