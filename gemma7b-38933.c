//Gemma-7B DATASET v1.0 Category: Data mining ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING_LENGTH 1024

void main()
{
    char str1[] = "This is a string of text that I am analyzing.";
    char str2[] = "Another string of text with different content.";
    char str3[] = "A third string with even more unique data.";

    // Create an array of pointers to strings
    char **arr = malloc(sizeof(char *) * 3);

    // Populate the array
    arr[0] = str1;
    arr[1] = str2;
    arr[2] = str3;

    // Calculate the entropy of each string
    int entropy[3];
    for (int i = 0; i < 3; i++)
    {
        entropy[i] = calculate_entropy(arr[i]);
    }

    // Print the entropy of each string
    for (int i = 0; i < 3; i++)
    {
        printf("The entropy of string %s is %d.\n", arr[i], entropy[i]);
    }

    // Free the memory allocated for the array
    free(arr);

    return 0;
}

int calculate_entropy(char *str)
{
    // Calculate the frequency of each character in the string
    int frequency[256] = {0};
    for (int i = 0; str[i] != '\0'; i++)
    {
        frequency[str[i]]++;
    }

    // Calculate the entropy of the string
    int entropy = 0;
    for (int i = 0; i < 256; i++)
    {
        if (frequency[i] > 0)
        {
            entropy += frequency[i] * log2(frequency[i]);
        }
    }

    return entropy;
}