//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A simple compression algorithm that replaces consecutive
// repeated characters with a single character followed by
// the number of repetitions.

// Compress the given string and store the result in the
// output buffer. The output buffer must be at least as long
// as the input string.

void compress(char *input, char *output)
{
    int i, j, count;

    i = j = count = 0;
    while (input[i] != '\0')
    {
        if (input[i] == input[i + 1])
        {
            count++;
        }
        else
        {
            output[j++] = input[i];
            if (count > 1)
            {
                output[j++] = '0' + count;
            }
            count = 0;
        }
        i++;
    }

    output[j] = '\0';
}

// Decompress the given string and store the result in the
// output buffer. The output buffer must be at least as long
// as the compressed string.

void decompress(char *input, char *output)
{
    int i, j, count;

    i = j = count = 0;
    while (input[i] != '\0')
    {
        if (input[i] >= '0' && input[i] <= '9')
        {
            count = input[i] - '0';
            i++;
        }
        else
        {
            while (count > 0)
            {
                output[j++] = input[i];
                count--;
            }
            i++;
        }
    }

    output[j] = '\0';
}

int main()
{
    char input[] = "aaabbbcccdddd";
    char output[100];

    // Compress the string
    compress(input, output);

    // Print the compressed string
    printf("Compressed string: %s\n", output);

    // Decompress the string
    decompress(output, input);

    // Print the decompressed string
    printf("Decompressed string: %s\n", input);

    return 0;
}