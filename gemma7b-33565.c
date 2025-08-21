//Gemma-7B DATASET v1.0 Category: Log analysis ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char cLog[] = "Today was a good day. The sun shone brightly, and the flowers bloomed. I went to the park with my friends, and we had a lot of fun.";

    // Analyze the text for common words
    char *commonWords[] = {"the", "a", "of", "and", "to", "I", "had", "I", "with"};
    int commonWordCount = 0;

    for (int i = 0; i < 9; i++)
    {
        if (strstr(cLog, commonWords[i]) != NULL)
        {
            commonWordCount++;
        }
    }

    // Print the number of common words
    printf("The number of common words in the text is: %d\n", commonWordCount);

    // Analyze the text for punctuation marks
    char *punctuationMarks[] = {".", ",", "?", "!", "*"};
    int punctuationMarkCount = 0;

    for (int i = 0; i < 5; i++)
    {
        if (strstr(cLog, punctuationMarks[i]) != NULL)
        {
            punctuationMarkCount++;
        }
    }

    // Print the number of punctuation marks
    printf("The number of punctuation marks in the text is: %d\n", punctuationMarkCount);

    // Analyze the text for vowels
    char *vowels[] = {"a", "e", "i", "o", "u"};
    int vowelCount = 0;

    for (int i = 0; i < 5; i++)
    {
        if (strstr(cLog, vowels[i]) != NULL)
        {
            vowelCount++;
        }
    }

    // Print the number of vowels
    printf("The number of vowels in the text is: %d\n", vowelCount);

    return 0;
}