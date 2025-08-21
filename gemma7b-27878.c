//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    // Define a string to be compressed
    char str[] = "This is a sample string to be compressed";

    // Calculate the length of the string
    int str_len = strlen(str);

    // Allocate memory for the compressed string
    char *comp_str = (char *)malloc((str_len / 2) * sizeof(char));

    // Compress the string
    compress(str, comp_str, str_len);

    // Print the compressed string
    printf("%s\n", comp_str);

    // Free the memory allocated for the compressed string
    free(comp_str);

    return 0;
}

void compress(char *str, char *comp_str, int str_len)
{
    int i = 0, j = 0, count = 1;

    // Iterate over the original string
    for (i = 0; i < str_len; i++)
    {
        // If the current character is the same as the previous character, increment the count
        if (str[i] == str[i - 1])
        {
            count++;
        }
        else
        {
            // If the count is greater than 1, write the character and its count
            if (count > 1)
            {
                comp_str[j++] = str[i - 1];
                comp_str[j++] = count - 1;
            }
            else
            {
                comp_str[j++] = str[i];
            }

            count = 1;
        }
    }

    // If the count is greater than 1 at the end of the string, write the character and its count
    if (count > 1)
    {
        comp_str[j++] = str[str_len - 1];
        comp_str[j++] = count - 1;
    }

    // Null terminate the compressed string
    comp_str[j] = '\0';
}