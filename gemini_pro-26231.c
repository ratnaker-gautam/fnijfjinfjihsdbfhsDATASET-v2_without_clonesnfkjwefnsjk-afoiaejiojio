//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to count the number of words in a string
int countWords(char *str)
{
    int count = 0;
    int i = 0;
    while (str[i] != '\0')
    {
        if (isspace(str[i]))
        {
            count++;
        }
        i++;
    }
    return count + 1; // Add one to account for the last word
}

// Function to count the number of characters in a string
int countChars(char *str)
{
    int count = 0;
    while (str[count] != '\0')
    {
        count++;
    }
    return count;
}

// Function to count the number of lines in a string
int countLines(char *str)
{
    int count = 0;
    int i = 0;
    while (str[i] != '\0')
    {
        if (str[i] == '\n')
        {
            count++;
        }
        i++;
    }
    return count + 1; // Add one to account for the last line
}

// Function to print the longest word in a string
void printLongestWord(char *str)
{
    int longestLength = 0;
    char longestWord[100];
    char currentWord[100];
    int i = 0;
    int j = 0;
    while (str[i] != '\0')
    {
        if (isspace(str[i]))
        {
            if (j > longestLength)
            {
                longestLength = j;
                strcpy(longestWord, currentWord);
            }
            j = 0;
        }
        else
        {
            currentWord[j] = str[i];
            j++;
        }
        i++;
    }
    if (j > longestLength)
    {
        longestLength = j;
        strcpy(longestWord, currentWord);
    }
    printf("Longest word: %s\n", longestWord);
}

// Function to print the shortest word in a string
void printShortestWord(char *str)
{
    int shortestLength = 100;
    char shortestWord[100];
    char currentWord[100];
    int i = 0;
    int j = 0;
    while (str[i] != '\0')
    {
        if (isspace(str[i]))
        {
            if (j < shortestLength)
            {
                shortestLength = j;
                strcpy(shortestWord, currentWord);
            }
            j = 0;
        }
        else
        {
            currentWord[j] = str[i];
            j++;
        }
        i++;
    }
    if (j < shortestLength)
    {
        shortestLength = j;
        strcpy(shortestWord, currentWord);
    }
    printf("Shortest word: %s\n", shortestWord);
}

// Function to print the average word length in a string
void printAvgWordLength(char *str)
{
    int totalChars = countChars(str);
    int totalWords = countWords(str);
    float avgWordLength = (float)totalChars / (float)totalWords;
    printf("Average word length: %.2f\n", avgWordLength);
}

int main()
{
    char str[] = "This is a sample string. It has some words and some numbers. It also has some punctuation marks.";

    printf("Number of words: %d\n", countWords(str));
    printf("Number of characters: %d\n", countChars(str));
    printf("Number of lines: %d\n", countLines(str));
    printLongestWord(str);
    printShortestWord(str);
    printAvgWordLength(str);

    return 0;
}