//Falcon2-11B DATASET v1.0 Category: Huffman Coding Implementation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ALPHABET_SIZE 256

// Helper function to calculate the number of times a character occurs in a string
int count_characters(char *str, char c) {
    int count = 0;
    for (int i = 0; i < strlen(str); i++) {
        if (str[i] == c)
            count++;
    }
    return count;
}

// Helper function to generate a Huffman code for a given character
void generate_huffman_code(char *code, char c, int index) {
    if (index == 0) {
        code[0] = c;
        code[1] = '\0';
        return;
    }

    int num_bits = 1 + count_characters(code, '0') / 2;

    char *left_code = (char *)malloc(sizeof(char) * num_bits);
    char *right_code = (char *)malloc(sizeof(char) * num_bits);

    generate_huffman_code(left_code, '0', num_bits);
    generate_huffman_code(right_code, '1', num_bits);

    code[0] = '0';
    code[1] = left_code[0];
    code[2] = right_code[0];

    for (int i = 2; i < num_bits; i++) {
        code[i + 1] = left_code[i] + right_code[i];
    }

    code[num_bits] = '\0';

    free(left_code);
    free(right_code);
}

// Main function to generate Huffman codes for all characters in an alphabet
void generate_huffman_codes(char *codes, char *alphabet) {
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        codes[i] = (char *)malloc(sizeof(char) * (1 + count_characters(alphabet, alphabet[i])));
        generate_huffman_code(codes[i], alphabet[i], 0);
    }
}

int main() {
    char alphabet[ALPHABET_SIZE] = "abcdefghijklmnopqrstuvwxyz";
    char *codes[ALPHABET_SIZE];

    generate_huffman_codes(codes, alphabet);

    for (int i = 0; i < ALPHABET_SIZE; i++) {
        printf("%c %s\n", alphabet[i], codes[i]);
    }

    return 0;
}