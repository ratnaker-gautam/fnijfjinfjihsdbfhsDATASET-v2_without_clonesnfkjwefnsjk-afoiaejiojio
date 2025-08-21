//Falcon-180B DATASET v1.0 Category: Text processing ; Style: sophisticated
#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<stdlib.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

char words[MAX_WORDS][MAX_WORD_LENGTH+1];
int numWords = 0;

void addWord(char* str)
{
    if(numWords >= MAX_WORDS)
    {
        printf("Error: too many words.\n");
        return;
    }

    int i = 0;
    while(str[i]!= '\0')
    {
        if(i >= MAX_WORD_LENGTH)
        {
            printf("Error: word too long.\n");
            return;
        }

        if(isalpha(str[i]))
        {
            words[numWords][i] = tolower(str[i]);
            i++;
        }
        else
        {
            printf("Error: non-alphabetic character.\n");
            return;
        }
    }

    words[numWords][i] = '\0';
    numWords++;
}

void printWords()
{
    if(numWords == 0)
    {
        printf("No words found.\n");
        return;
    }

    for(int i=0; i<numWords; i++)
    {
        printf("%s ", words[i]);
    }
}

int main()
{
    char input[MAX_WORD_LENGTH+1];
    char ch;
    int isWord = 0;

    printf("Enter text: ");
    fgets(input, MAX_WORD_LENGTH+1, stdin);

    for(int i=0; i<strlen(input); i++)
    {
        ch = input[i];

        if(isalpha(ch))
        {
            isWord = 1;
        }
        else if(isWord)
        {
            isWord = 0;
            addWord(input+i-isWord);
        }
    }

    printWords();

    return 0;
}