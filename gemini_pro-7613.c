//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 1024

// Function to compress a string using LZW algorithm
unsigned char *lzw_compress(char *str)
{
    // Initialize the dictionary with ASCII codes for single characters
    char *dict[MAX_LEN];
    for (int i = 0; i < 256; i++)
        dict[i] = (char *)malloc(2);

    for (int i = 0; i < 256; i++)
        dict[i][0] = (char)i;

    // Initialize the code table with ASCII codes for single characters
    int code_table[MAX_LEN];
    for (int i = 0; i < 256; i++)
        code_table[i] = i;

    int code = 256; // Next available code

    // Compress the string
    unsigned char *compressed_str = (unsigned char *)malloc(strlen(str) * 2);
    int compressed_len = 0;
    char *p = str;
    while (*p != '\0')
    {
        int k = 0;
        while (dict[k] != NULL && strcmp(dict[k], p) != 0)
            k++;

        if (dict[k] != NULL)
            compressed_str[compressed_len++] = (unsigned char)code_table[k];
        else
        {
            compressed_str[compressed_len++] = (unsigned char)code_table[*p];
            dict[code] = (char *)malloc(strlen(p) + 1);
            strcpy(dict[code++], p);
        }
        p++;
    }

    return compressed_str;
}

// Function to decompress a string using LZW algorithm
char *lzw_decompress(unsigned char *compressed_str, int compressed_len)
{
    // Initialize the dictionary with ASCII codes for single characters
    char *dict[MAX_LEN];
    for (int i = 0; i < 256; i++)
        dict[i] = (char *)malloc(2);

    for (int i = 0; i < 256; i++)
        dict[i][0] = (char)i;

    // Initialize the code table with ASCII codes for single characters
    int code_table[MAX_LEN];
    for (int i = 0; i < 256; i++)
        code_table[i] = i;

    int code = 256; // Next available code

    // Decompress the string
    char *decompressed_str = (char *)malloc(compressed_len * 2);
    int decompressed_len = 0;
    int p = 0;
    int w = compressed_str[p++];
    while (p < compressed_len)
    {
        int k = 0;
        while (dict[k] != NULL && code_table[k] != w)
            k++;

        if (dict[k] != NULL)
            strcat(decompressed_str, dict[k]);
        else
        {
            dict[code] = (char *)malloc(strlen(decompressed_str) + 2);
            sprintf(dict[code++], "%s%c", decompressed_str, w);
            strcat(decompressed_str, decompressed_str + strlen(decompressed_str) - 1);
        }
        w = compressed_str[p++];
    }

    return decompressed_str;
}

// Main function
int main()
{
    // Input string
    char str[] = "TOBEORNOTTOBEORTOBEORNOT";

    // Compress the string
    unsigned char *compressed_str = lzw_compress(str);

    // Print the compressed string
    printf("Compressed string: ");
    for (int i = 0; i < strlen(compressed_str); i++)
        printf("%02X ", compressed_str[i]);
    printf("\n");

    // Decompress the string
    char *decompressed_str = lzw_decompress(compressed_str, strlen(compressed_str));

    // Print the decompressed string
    printf("Decompressed string: %s\n", decompressed_str);

    return 0;
}