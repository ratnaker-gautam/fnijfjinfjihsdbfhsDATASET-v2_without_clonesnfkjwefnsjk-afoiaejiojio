//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: happy
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_SIZE 1000
#define MAX_LINE_SIZE 10000

// Function to count the number of words in a sentence
int countWords(char* sentence)
{
    int count = 0;
    char* word = strtok(sentence, ",.?!;:");
    while (word!= NULL)
    {
        count++;
        word = strtok(NULL, ",.?!;:");
    }
    return count;
}

// Function to count the total number of characters in a sentence
int countChars(char* sentence)
{
    int count = 0;
    while (*sentence!= '\0')
    {
        count++;
        sentence++;
    }
    return count;
}

// Function to count the number of sentences in a paragraph
int countSentences(char* paragraph)
{
    int count = 0;
    char* sentence = strtok(paragraph, ".?!;:");
    while (sentence!= NULL)
    {
        count++;
        sentence = strtok(NULL, ".?!;:");
    }
    return count;
}

int main()
{
    // Prompt the user to enter a paragraph
    printf("Enter a paragraph: ");
    char paragraph[MAX_LINE_SIZE];
    fgets(paragraph, MAX_LINE_SIZE, stdin);

    // Remove newline character from the end of the paragraph
    paragraph[strcspn(paragraph, "\n")] = '\0';

    // Count the number of words, characters and sentences in the paragraph
    int numWords = countWords(paragraph);
    int numChars = countChars(paragraph);
    int numSentences = countSentences(paragraph);

    // Print the results
    printf("Number of words: %d\n", numWords);
    printf("Number of characters: %d\n", numChars);
    printf("Number of sentences: %d\n", numSentences);

    return 0;
}