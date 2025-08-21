//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 1024

// Function to compress a string using Lempel-Ziv-Welch (LZW) algorithm
char *lzw_compress(char *str)
{
    // Initialize the dictionary with ASCII codes
    int dict_size = 256;
    char *dict[256];
    for (int i = 0; i < 256; i++) {
        dict[i] = malloc(2);
        dict[i][0] = i;
        dict[i][1] = '\0';
    }

    // Initialize the output buffer
    int out_len = 0;
    char *out_buf = malloc(MAX_LEN);

    // Initialize the current code and the previous code
    int curr_code = 256;
    int prev_code = -1;

    // Iterate over the string
    int i = 0;
    while (str[i] != '\0') {
        // Check if the current code is in the dictionary
        int code = find_code(dict, dict_size, str[i]);

        // If the current code is not in the dictionary, add it to the dictionary and output the previous code
        if (code == -1) {
            add_code(dict, &dict_size, prev_code, str[i]);
            out_buf[out_len++] = prev_code;
            prev_code = curr_code;
        }
        // Otherwise, update the previous code and continue
        else {
            prev_code = code;
        }

        // Increment the current code
        curr_code++;
        i++;
    }

    // Output the last code
    out_buf[out_len++] = prev_code;

    // Return the compressed string
    return out_buf;
}

// Function to decompress a string using LZW algorithm
char *lzw_decompress(char *str)
{
    // Initialize the dictionary with ASCII codes
    int dict_size = 256;
    char *dict[256];
    for (int i = 0; i < 256; i++) {
        dict[i] = malloc(2);
        dict[i][0] = i;
        dict[i][1] = '\0';
    }

    // Initialize the output buffer
    int out_len = 0;
    char *out_buf = malloc(MAX_LEN);

    // Initialize the current code and the previous code
    int curr_code = 256;
    int prev_code = -1;

    // Iterate over the string
    int i = 0;
    while (str[i] != '\0') {
        // Get the current code from the input string
        int code = str[i++];

        // If the current code is not in the dictionary, add it to the dictionary and output the previous code
        if (code == -1) {
            add_code(dict, &dict_size, prev_code, str[i]);
            out_buf[out_len++] = prev_code;
            prev_code = curr_code;
        }
        // Otherwise, update the previous code and continue
        else {
            prev_code = code;
        }

        // Increment the current code
        curr_code++;
    }

    // Output the last code
    out_buf[out_len++] = prev_code;

    // Return the decompressed string
    return out_buf;
}

// Function to find the code for a given string in the dictionary
int find_code(char *dict[], int dict_size, char *str)
{
    for (int i = 0; i < dict_size; i++) {
        if (strcmp(dict[i], str) == 0) {
            return i;
        }
    }

    // Return -1 if the string is not found
    return -1;
}

// Function to add a new code to the dictionary
void add_code(char *dict[], int *dict_size, int prev_code, char c)
{
    // Allocate memory for the new code
    dict[*dict_size] = malloc(strlen(dict[prev_code]) + 2);

    // Copy the previous code to the new code
    strcpy(dict[*dict_size], dict[prev_code]);

    // Append the new character to the new code
    dict[*dict_size][strlen(dict[*dict_size])] = c;
    dict[*dict_size][strlen(dict[*dict_size]) + 1] = '\0';

    // Increment the dictionary size
    (*dict_size)++;
}

// Main function
int main()
{
    // Get the input string from the user
    char str[MAX_LEN];
    printf("Enter a string to compress: ");
    scanf("%s", str);

    // Compress the string using LZW algorithm
    char *compressed_str = lzw_compress(str);

    // Print the compressed string
    printf("Compressed string: %s\n", compressed_str);

    // Decompress the compressed string using LZW algorithm
    char *decompressed_str = lzw_decompress(compressed_str);

    // Print the decompressed string
    printf("Decompressed string: %s\n", decompressed_str);

    return 0;
}