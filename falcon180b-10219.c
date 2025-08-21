//Falcon-180B DATASET v1.0 Category: Compression algorithms ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BYTES 4096

char *compress(char *input, int *output_size)
{
    int input_size = strlen(input);
    char *output = malloc(MAX_BYTES);
    int output_index = 0;
    int i = 0;
    int count = 1;

    while (i < input_size)
    {
        if (input[i] == input[i+1])
        {
            count++;
        }
        else
        {
            output[output_index++] = input[i];
            output[output_index++] = count;
            count = 1;
        }
        i++;
    }

    output[output_index++] = input[i-1];
    output[output_index++] = count;

    output[output_index] = '\0';
    *output_size = output_index;

    return output;
}

char *decompress(char *input, int *output_size)
{
    int input_size = strlen(input);
    char *output = malloc(input_size + 1);
    int output_index = 0;
    int i = 0;

    while (i < input_size)
    {
        if (input[i]!= '\0')
        {
            int count = input[i];
            while (count > 0)
            {
                output[output_index++] = input[i+1];
                count--;
            }
            i += 2;
        }
        else
        {
            output[output_index++] = input[i];
            i++;
        }
    }

    output[output_index] = '\0';
    *output_size = output_index;

    return output;
}

int main()
{
    char *input = "aaabbbbbccccdddd";
    int input_size = strlen(input);
    int output_size;
    char *compressed = compress(input, &output_size);
    char *decompressed = decompress(compressed, &output_size);

    printf("Input: %s\n", input);
    printf("Compressed: %s\n", compressed);
    printf("Decompressed: %s\n", decompressed);

    free(compressed);
    free(decompressed);

    return 0;
}