//Falcon2-11B DATASET v1.0 Category: Word Count Tool ; Style: detailed
#include <stdio.h>
#include <string.h>

// Function to count the number of words in a sentence
int countWords(char *str)
{
    int count = 0;
    char *word;

    while ((word = strsep(&str, " \n"))!= NULL) {
        count++;
    }

    return count;
}

// Function to count the number of characters in a sentence
int countChars(char *str)
{
    int count = 0;

    while (*str!= '\0') {
        count++;
        str++;
    }

    return count;
}

// Function to count the number of lines in a sentence
int countLines(char *str)
{
    int count = 0;

    while (*str!= '\n' && *str!= '\0') {
        str++;
    }

    return count;
}

// Function to print the word count, character count, and line count of a sentence
void printWordCount(char *str)
{
    int wordCount = countWords(str);
    int charCount = countChars(str);
    int lineCount = countLines(str);

    printf("Word count: %d\n", wordCount);
    printf("Character count: %d\n", charCount);
    printf("Line count: %d\n", lineCount);
}

int main()
{
    char sentence[] = "This is a sample sentence. It contains some words and characters. And it has some lines too.";

    printf("Word count: %d\n", countWords(sentence));
    printf("Character count: %d\n", countChars(sentence));
    printf("Line count: %d\n", countLines(sentence));

    return 0;
}