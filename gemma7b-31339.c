//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>

int main()
{
    char str[] = "This is a sample string to be compressed.";
    int str_len = strlen(str);

    // Allocate memory for the compressed data
    int comp_size = str_len / 2 + 1;
    char *comp = malloc(comp_size);

    // Compress the string
    compress(str, comp, str_len);

    // Print the compressed data
    printf("Compressed data: ");
    for (int i = 0; i < comp_size; i++)
    {
        printf("%c ", comp[i]);
    }

    // Free the allocated memory
    free(comp);

    return 0;
}

void compress(char *str, char *comp, int str_len)
{
    int i = 0, j = 0, count = 1;
    char prev = str[0];

    // Iterate over the string
    for (i = 1; i < str_len; i++)
    {
        // If the current character is the same as the previous character, increment the count
        if (str[i] == prev)
        {
            count++;
        }
        // Otherwise, store the previous character and its count in the compressed data
        else
        {
            comp[j] = prev;
            comp[j+1] = count;
            j += 2;
            prev = str[i];
            count = 1;
        }
    }

    // Store the final character and its count
    comp[j] = prev;
    comp[j+1] = count;
    j += 2;

    // The compressed data is stored in comp from the beginning to comp[j-1]
}