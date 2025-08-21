//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_SIZE 100

// Function to split a string into words
void split(char* str, char** words)
{
    char* word = strtok(str, ",.?!;:");
    int count = 0;
    while(word!= NULL)
    {
        if(count >= MAX_WORD_SIZE)
        {
            break;
        }
        words[count] = word;
        count++;
        word = strtok(NULL, ",.?!;:");
    }
}

// Function to count the frequency of words in a string
void count_words(char** words, int size)
{
    int count = 0;
    for(int i = 0; i < size; i++)
    {
        if(strlen(words[i]) > 0)
        {
            count++;
        }
    }
    printf("Total number of words: %d\n", count);
}

// Function to print the frequency of words in a string
void print_frequency(char** words, int size)
{
    printf("Word\tFrequency\n");
    for(int i = 0; i < size; i++)
    {
        if(strlen(words[i]) > 0)
        {
            int frequency = 1;
            for(int j = i+1; j < size; j++)
            {
                if(strcmp(words[i], words[j]) == 0)
                {
                    frequency++;
                }
            }
            printf("%s\t%d\n", words[i], frequency);
        }
    }
}

int main()
{
    char* str = "The quick brown fox jumps over the lazy dog. The lazy dog is not amused.";
    char** words;
    int size;

    split(str, &words);
    size = strlen(words[0]) > 0? 1 : 0;
    for(int i = 0; i < size; i++)
    {
        size++;
        words[i] = malloc(MAX_WORD_SIZE * sizeof(char));
        strcpy(words[i], words[i-1]);
    }
    words[size-1] = NULL;

    count_words(words, size);
    print_frequency(words, size);

    for(int i = 0; i < size; i++)
    {
        free(words[i]);
    }
    free(words);

    return 0;
}