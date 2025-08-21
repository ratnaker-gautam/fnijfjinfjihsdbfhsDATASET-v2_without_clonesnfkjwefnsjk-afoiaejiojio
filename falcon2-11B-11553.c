//Falcon2-11B DATASET v1.0 Category: Huffman Coding Implementation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

// Function to build Huffman tree
void build_huffman_tree(int *frequency_array, int *huffman_code) {
    int i, j, k;
    int min_index = 0;
    int min_freq = frequency_array[0];

    // Find the node with minimum frequency
    for (i = 1; i < 256; i++) {
        if (frequency_array[i] < min_freq) {
            min_index = i;
            min_freq = frequency_array[i];
        }
    }

    // Assign the minimum frequency to its node
    frequency_array[min_index] = 0;

    // Create two empty arrays to store the paths to leaf nodes
    int left_path[256], right_path[256];

    // Populate left and right paths
    for (i = 1; i < 256; i++) {
        if (frequency_array[i] == min_freq) {
            left_path[i] = 0;
            right_path[i] = 1;
        } else {
            left_path[i] = 1;
            right_path[i] = 0;
        }
    }

    // Recursively build Huffman tree
    build_huffman_tree(frequency_array, left_path);
    build_huffman_tree(frequency_array, right_path);

    // Combine the paths to form the Huffman code
    for (i = 1; i < 256; i++) {
        huffman_code[i] = left_path[i] + (right_path[i] << 1);
    }
}

// Function to encode a string using Huffman coding
void encode_huffman_code(char *input_string, int *huffman_code) {
    int i;
    char *c;

    // Convert input string to character array
    c = (char*) malloc(strlen(input_string) + 1);
    strcpy(c, input_string);

    // Encode the string using Huffman code
    for (i = 0; c[i]!= '\0'; i++) {
        int index = c[i] - 'A';
        if (index >= 0 && index < 256) {
            printf("%d ", huffman_code[index]);
        }
    }
    printf("\n");
}

// Function to decode a Huffman encoded string
void decode_huffman_code(int *huffman_code) {
    int i;

    // Decode the Huffman code and print the characters
    for (i = 0; i < 256; i++) {
        if (huffman_code[i] == 0) {
            printf(" ");
        } else {
            printf("%c", 'A' + huffman_code[i]);
        }
    }
    printf("\n");
}

int main() {
    int frequency_array[256];
    int huffman_code[256];

    // Generate random frequency array
    for (int i = 0; i < 256; i++) {
        frequency_array[i] = rand() % 10;
    }

    // Build Huffman tree
    build_huffman_tree(frequency_array, huffman_code);

    // Encode a sample string
    char input_string[] = "Huffman Coding is a lossless data compression algorithm.";
    encode_huffman_code(input_string, huffman_code);

    // Decode the Huffman encoded string
    decode_huffman_code(huffman_code);

    return 0;
}