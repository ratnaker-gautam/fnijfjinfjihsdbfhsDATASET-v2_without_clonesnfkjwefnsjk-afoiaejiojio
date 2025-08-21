//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

int main()
{
    char str[] = "A Baker Street resident, Sherlock Holmes, was known for his unparalleled deductive abilities.";
    int len = 0;
    char compressedStr[100];

    // Calculate the length of the string
    for (len = 0; str[len] != '\0'; len++) {}

    // Compress the string
    compress(str, compressedStr, len);

    // Print the compressed string
    printf("Compressed string: %s\n", compressedStr);

    return 0;
}

void compress(char *str, char *compressedStr, int len)
{
    int i = 0, j = 0, count = 1, repeat = 0;
    char prevChar = str[0];

    // Iterate over the string
    for (i = 0; i < len; i++)
    {
        // If the current character is the same as the previous character, increment the count
        if (str[i] == prevChar)
        {
            count++;
        }
        // Otherwise, write the previous character and its count to the compressed string
        else
        {
            compressedStr[j++] = prevChar;
            compressedStr[j++] = (count - 1) + 'a';
            prevChar = str[i];
            count = 1;
        }
    }

    // Write the remaining characters and their count
    compressedStr[j++] = prevChar;
    compressedStr[j++] = (count - 1) + 'a';

    // Null terminate the compressed string
    compressedStr[j] = '\0';
}