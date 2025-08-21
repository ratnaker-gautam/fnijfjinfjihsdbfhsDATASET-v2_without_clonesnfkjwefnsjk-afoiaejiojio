//Falcon2-11B DATASET v1.0 Category: Compression algorithms ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Custom C Compression Algorithm

int main()
{
    char input[] = "This is a test string";
    char compressed[100];
    char output[100];

    int i, j, k;
    int len = strlen(input);

    // Count the number of occurrences of each character
    int* count = (int*) malloc(sizeof(int) * 256);
    memset(count, 0, sizeof(int) * 256);

    for (i = 0; i < len; i++)
    {
        count[input[i]]++;
    }

    // Compress the string
    int pos = 0;
    int prev = -1;
    int lenCompressed = 0;
    int index = 0;
    for (i = 0; i < len; i++)
    {
        if (count[input[i]] > 1)
        {
            if (prev!= input[i])
            {
                if (pos!= 0)
                {
                    strcat(compressed, &input[pos]);
                    strcat(compressed, &input[index]);
                    strcat(output, compressed);
                    pos = 0;
                }
                index++;
            }
            prev = input[i];
            pos++;
        }
    }

    // Write the compressed string to output
    if (pos!= 0)
    {
        strcat(compressed, &input[pos]);
        strcat(compressed, &input[index]);
        strcat(output, compressed);
    }

    // Free the memory
    free(count);

    printf("%s\n", output);

    return 0;
}