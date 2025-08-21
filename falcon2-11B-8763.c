//Falcon2-11B DATASET v1.0 Category: Compression algorithms ; Style: rigorous
#include <stdio.h>
#include <string.h>

// Function to compress the given string
char* compress(char* str)
{
    // Allocate memory for the compressed string
    int len = strlen(str);
    char* compressed_str = (char*)malloc(len * 2 + 1);

    // Iterate through the string and compress it
    int i = 0, j = 0;
    while (i < len)
    {
        // Find the longest consecutive sequence of characters
        int count = 1;
        while (i + 1 < len && str[i] == str[i + 1])
        {
            count++;
            i++;
        }

        // Replace the sequence with a single character
        if (count > 1)
        {
            compressed_str[j] = str[i];
            j++;
            for (int k = 1; k < count; k++)
            {
                compressed_str[j] = str[i + k];
                j++;
            }
            i += count - 1;
        }
        else
        {
            compressed_str[j] = str[i];
            j++;
            i++;
        }
    }

    // Add null terminator to the compressed string
    compressed_str[j] = '\0';

    // Free the memory allocated for the original string
    free(str);

    return compressed_str;
}

// Function to decompress the given compressed string
char* decompress(char* compressed_str)
{
    // Allocate memory for the decompressed string
    int len = strlen(compressed_str);
    char* decompressed_str = (char*)malloc((len + 1) * sizeof(char));

    // Iterate through the compressed string and decompress it
    int i = 0, j = 0;
    while (i < len)
    {
        // Find the length of the next compressed sequence
        int count = 1;
        while (i + 1 < len && compressed_str[i] == compressed_str[i + 1])
        {
            count++;
            i++;
        }

        // Replace the sequence with the decompressed string
        decompressed_str[j] = compressed_str[i];
        j++;
        for (int k = 1; k < count; k++)
        {
            decompressed_str[j] = compressed_str[i + k];
            j++;
        }
        i += count;
    }

    // Add null terminator to the decompressed string
    decompressed_str[j] = '\0';

    return decompressed_str;
}

// Function to test the compression and decompression algorithms
int main()
{
    char str[] = "aaabbbccccdddd";
    char* compressed_str = compress(str);
    printf("Compressed string: %s\n", compressed_str);
    free(compressed_str);

    char* decompressed_str = decompress(compressed_str);
    printf("Decompressed string: %s\n", decompressed_str);
    free(decompressed_str);

    return 0;
}