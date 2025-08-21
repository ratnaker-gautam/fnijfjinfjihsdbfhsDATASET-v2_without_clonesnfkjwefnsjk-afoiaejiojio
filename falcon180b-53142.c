//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: shocked
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct WordCount
{
    char word[MAX_WORD_LENGTH];
    int count;
};

int main()
{
    FILE *fp;
    char line[MAX_WORD_LENGTH];
    char *token;
    struct WordCount words[MAX_WORDS];
    int numWords = 0;
    int i;

    fp = fopen("input.txt", "r");
    if(fp == NULL)
    {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    while(fgets(line, MAX_WORD_LENGTH, fp)!= NULL)
    {
        token = strtok(line, ",.!?;:\"'`[]{}()<>");
        while(token!= NULL)
        {
            if(numWords >= MAX_WORDS)
            {
                printf("Error: Too many words in file.\n");
                exit(1);
            }

            strcpy(words[numWords].word, token);
            words[numWords].count = 1;
            numWords++;

            token = strtok(NULL, ",.!?;:\"'`[]{}()<>");
        }
    }

    fclose(fp);

    for(i=0; i<numWords; i++)
    {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}