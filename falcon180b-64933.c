//Falcon-180B DATASET v1.0 Category: Educational ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_STR_LEN 10000
#define MAX_WORD_LEN 50
#define MAX_LINE_LEN 1000
#define MAX_NUM_WORDS 1000

// Function prototypes
void countWords(char* str);
void countLines(FILE* file);
void countChars(FILE* file);
void countWordsInFile(FILE* file);

int main(int argc, char* argv[])
{
    if (argc < 2)
    {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL)
    {
        printf("Error opening file.\n");
        return 1;
    }

    countWordsInFile(file);

    fclose(file);
    return 0;
}

void countWords(char* str)
{
    int numWords = 0;
    char* word = strtok(str, " \t\n\r\f\v");
    while (word!= NULL)
    {
        numWords++;
        word = strtok(NULL, " \t\n\r\f\v");
    }
    printf("Number of words: %d\n", numWords);
}

void countLines(FILE* file)
{
    int numLines = 0;
    char line[MAX_LINE_LEN];
    while (fgets(line, MAX_LINE_LEN, file)!= NULL)
    {
        numLines++;
    }
    printf("Number of lines: %d\n", numLines);
}

void countChars(FILE* file)
{
    int numChars = 0;
    char c;
    while ((c = fgetc(file))!= EOF)
    {
        numChars++;
        if (isalpha(c))
        {
            printf("Number of alphabets: %d\n", numChars);
            break;
        }
    }
}

void countWordsInFile(FILE* file)
{
    int numWords = 0;
    char line[MAX_LINE_LEN];
    while (fgets(line, MAX_LINE_LEN, file)!= NULL)
    {
        int wordCount = 0;
        char* word = strtok(line, " \t\n\r\f\v");
        while (word!= NULL)
        {
            wordCount++;
            word = strtok(NULL, " \t\n\r\f\v");
        }
        numWords += wordCount;
    }
    printf("Number of words in file: %d\n", numWords);
}