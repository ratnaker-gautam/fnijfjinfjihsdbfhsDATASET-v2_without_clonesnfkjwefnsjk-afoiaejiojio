//Gemma-7B DATASET v1.0 Category: Text processing ; Style: creative
#include <stdio.h>
#include <string.h>

int main()
{
    char str1[] = "This is a string with various punctuation marks, including commas, periods, and exclamation marks.";
    char str2[] = "A string with a lot of vowels.";
    char str3[] = "A string with a lot of repeated characters.";

    // Function to remove punctuation marks from a string
    void removePunctuation(char *str)
    {
        str = strstr(str, ",");
        while (str)
        {
            *str = '\0';
            str = strstr(str, ",");
        }

        str = strstr(str, ".");
        while (str)
        {
            *str = '\0';
            str = strstr(str, ".");
        }

        str = strstr(str, "!");
        while (str)
        {
            *str = '\0';
            str = strstr(str, "!");
        }
    }

    // Function to find the most frequent character in a string
    char findMostFrequentCharacter(char *str)
    {
        int characterFrequency[256] = {0};
        char mostFrequentCharacter = '\0';

        for (int i = 0; str[i] != '\0'; i++)
        {
            characterFrequency[str[i]]++;
        }

        for (int i = 0; i < 256; i++)
        {
            if (characterFrequency[i] > characterFrequency[mostFrequentCharacter])
            {
                mostFrequentCharacter = (char)i;
            }
        }

        return mostFrequentCharacter;
    }

    // Remove punctuation marks from str1, str2, and str3
    removePunctuation(str1);
    removePunctuation(str2);
    removePunctuation(str3);

    // Find the most frequent character in str1, str2, and str3
    char mostFrequentCharacter1 = findMostFrequentCharacter(str1);
    char mostFrequentCharacter2 = findMostFrequentCharacter(str2);
    char mostFrequentCharacter3 = findMostFrequentCharacter(str3);

    // Print the most frequent character for each string
    printf("The most frequent character in %s is %c.\n", str1, mostFrequentCharacter1);
    printf("The most frequent character in %s is %c.\n", str2, mostFrequentCharacter2);
    printf("The most frequent character in %s is %c.\n", str3, mostFrequentCharacter3);

    return 0;
}