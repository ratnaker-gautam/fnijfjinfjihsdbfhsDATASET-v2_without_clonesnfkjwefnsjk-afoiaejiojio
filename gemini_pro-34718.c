//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

// Romeo and Juliet compression algorithm
char *compress(char *input)
{
    int len = strlen(input);
    char *output = malloc(len + 1);
    int i, j, k;

    // Juliet: "O Romeo, Romeo! Wherefore art thou Romeo?"
    // Romeo: "Call me not Romeo, fair maid, for I am no Romeo."
    for (i = 0, j = 0; i < len; i++)
    {
        if (input[i] == 'R' && input[i+1] == 'o' && input[i+2] == 'm' && input[i+3] == 'e' && input[i+4] == 'o')
        {
            output[j++] = '*';
            i += 4;
        }
        else if (input[i] == 'J' && input[i+1] == 'u' && input[i+2] == 'l' && input[i+3] == 'i' && input[i+4] == 'e' && input[i+5] == 't')
        {
            output[j++] = '#';
            i += 5;
        }
        else
        {
            output[j++] = input[i];
        }
    }

    // Return the compressed string
    output[j] = '\0';
    return output;
}

// Decompression function
char *decompress(char *input)
{
    int len = strlen(input);
    char *output = malloc(len * 2 + 1);
    int i, j, k;

    // Juliet: "O Romeo, Romeo! Wherefore art thou Romeo?"
    // Romeo: "Call me not Romeo, fair maid, for I am no Romeo."
    for (i = 0, j = 0; i < len; i++)
    {
        if (input[i] == '*')
        {
            for (k = 0; k < 5; k++)
            {
                output[j++] = "Romeo"[k];
            }
        }
        else if (input[i] == '#')
        {
            for (k = 0; k < 6; k++)
            {
                output[j++] = "Juliet"[k];
            }
        }
        else
        {
            output[j++] = input[i];
        }
    }

    // Return the decompressed string
    output[j] = '\0';
    return output;
}

int main()
{
    char input[] = "O Romeo, Romeo! Wherefore art thou Romeo? Call me not Romeo, fair maid, for I am no Romeo.";
    char *compressed = compress(input);
    char *decompressed = decompress(compressed);

    printf("Original string: %s\n", input);
    printf("Compressed string: %s\n", compressed);
    printf("Decompressed string: %s\n", decompressed);

    free(compressed);
    free(decompressed);

    return 0;
}