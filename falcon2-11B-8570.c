//Falcon2-11B DATASET v1.0 Category: Word Frequency Counter ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to count the frequency of each word in a string
void count_word_freq(char* str)
{
    // Initialize frequency array
    int freq[256] = {0};

    // Iterate through each character in the string
    for (int i = 0; i < strlen(str); i++)
    {
        char c = str[i];

        // Increment frequency of character
        freq[c]++;
    }

    // Iterate through each character again to count frequency of words
    for (int i = 0; i < strlen(str); i++)
    {
        char c = str[i];

        // Skip non-alphabetic characters
        if (!isalpha(c))
            continue;

        // Find start of word
        int j = i;
        while (j < strlen(str) && isalpha(str[j]))
            j++;

        // Find end of word
        int k = j;
        while (k < strlen(str) && isalpha(str[k]))
            k++;

        // Skip non-alphabetic characters in word
        while (k < strlen(str) &&!isalpha(str[k]))
            k++;

        // Increment frequency of word
        int word_freq = 0;
        while (j < k)
        {
            word_freq += freq[str[j++]];
        }

        printf("%s %d\n", str + i, word_freq);
    }
}

int main()
{
    char str[] = "The quick brown fox jumps over the lazy dog";

    // Count frequency of each word
    count_word_freq(str);

    return 0;
}