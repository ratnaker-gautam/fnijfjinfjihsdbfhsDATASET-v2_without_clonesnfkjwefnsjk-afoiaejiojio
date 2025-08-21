//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFSIZE 1024

char *compress(char *input, int *output_len)
{
    int i, j, k, count;
    char *output;
    int output_idx, output_cap;

    output_idx = 0;
    output_cap = BUFSIZE;
    output = malloc(output_cap);
    if (output == NULL)
    {
        return NULL;
    }

    for (i = 0; i < strlen(input); i++)
    {
        if (output_idx >= output_cap)
        {
            output_cap *= 2;
            output = realloc(output, output_cap);
            if (output == NULL)
            {
                return NULL;
            }
        }

        count = 1;
        for (j = i + 1; j < strlen(input); j++)
        {
            if (input[j] == input[i])
            {
                count++;
            }
            else
            {
                break;
            }
        }

        if (count > 1)
        {
            output[output_idx++] = input[i];
            output[output_idx++] = count + '0';
        }
        else
        {
            output[output_idx++] = input[i];
        }

        i += count - 1;
    }

    *output_len = output_idx;
    return output;
}

int main(void)
{
    char *input = "aaabbbcccddeeeeffff";
    char *output;
    int output_len;

    output = compress(input, &output_len);
    if (output == NULL)
    {
        return EXIT_FAILURE;
    }

    printf("Compressed: %s\n", output);
    free(output);
    return EXIT_SUCCESS;
}