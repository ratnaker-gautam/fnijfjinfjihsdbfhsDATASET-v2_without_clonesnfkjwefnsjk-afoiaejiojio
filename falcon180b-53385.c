//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: artistic
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

// Function to count words in a sentence
int countWords(char *sentence)
{
    int count = 0;
    char *word = strtok(sentence, ",.?!-");

    while (word!= NULL)
    {
        count++;
        word = strtok(NULL, ",.?!-");
    }

    return count;
}

// Function to count characters in a sentence
int countCharacters(char *sentence)
{
    int count = 0;

    while (*sentence!= '\0')
    {
        count++;
        sentence++;
    }

    return count;
}

// Function to count sentences in a paragraph
int countSentences(char *paragraph)
{
    int count = 0;
    char *sentence = strtok(paragraph, ".?!");

    while (sentence!= NULL)
    {
        count++;
        sentence = strtok(NULL, ".?!");
    }

    return count;
}

// Function to count paragraphs in a text
int countParagraphs(char *text)
{
    int count = 0;
    char *paragraph = strtok(text, "\n\r");

    while (paragraph!= NULL)
    {
        count++;
        paragraph = strtok(NULL, "\n\r");
    }

    return count;
}

int main()
{
    char text[10000];
    char sentence[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    int i, j, k;

    // Get input text from user
    printf("Enter a text: ");
    fgets(text, sizeof(text), stdin);

    // Remove newline character
    text[strcspn(text, "\n")] = '\0';

    // Count words, characters and sentences
    int wordCount = 0;
    int charCount = 0;
    int sentCount = 0;
    int paraCount = 0;

    char *p = strtok(text, ".");

    while (p!= NULL)
    {
        sentCount++;

        strcpy(sentence, p);
        wordCount += countWords(sentence);
        charCount += countCharacters(sentence);

        p = strtok(NULL, ".");
    }

    paraCount = sentCount;

    // Print results
    printf("\nWord count: %d\n", wordCount);
    printf("Character count: %d\n", charCount);
    printf("Sentence count: %d\n", sentCount);
    printf("Paragraph count: %d\n", paraCount);

    return 0;
}