//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BUFFER_SIZE 1024
#define PROBABILITY 0.5

// Define a struct to represent a symbol in the compression format
struct symbol {
    char letter; // the letter of the symbol (a-z)
    int frequency; // the frequency of the symbol in the input data
};

// Define a function to compress the input data
void compress(char *input, int length, struct symbol *symbols) {
    int i, j, k;
    int current_symbol;
    int prev_symbol;
    int frequency_count[26]; // array to count the frequency of each symbol

    // Initialize the frequency count array
    for (i = 0; i < 26; i++) {
        frequency_count[i] = 0;
    }

    // Loop through the input data and count the frequency of each symbol
    for (i = 0; i < length; i++) {
        current_symbol = input[i];
        frequency_count[current_symbol - 'a']++;
    }

    // Sort the frequency count array in descending order
    for (i = 0; i < 26; i++) {
        for (j = i + 1; j < 26; j++) {
            if (frequency_count[j] > frequency_count[i]) {
                prev_symbol = symbols[i].letter;
                symbols[i].letter = symbols[j].letter;
                symbols[j].letter = prev_symbol;
                frequency_count[j] = frequency_count[i];
            }
        }
    }

    // Loop through the input data and compress it using the new symbol order
    for (i = 0; i < length; i++) {
        current_symbol = input[i];
        if (current_symbol == symbols[i].letter) {
            // If the current symbol is the same as the previous symbol,
            //   use a shorter representation of the symbol
            if (prev_symbol != symbols[i].letter) {
                // If the current symbol is not the same as the previous symbol,
                //   use the longer representation of the symbol
                symbols[i].frequency = frequency_count[current_symbol - 'a'];
            } else {
                // If the current symbol is the same as the previous symbol,
                //   use the shorter representation of the symbol
                symbols[i].frequency = 1;
            }
        } else {
            // If the current symbol is not the same as the previous symbol,
            //   use the longer representation of the symbol
            symbols[i].frequency = frequency_count[current_symbol - 'a'];
        }
        prev_symbol = current_symbol;
    }

    // Print the compressed data
    for (i = 0; i < length; i++) {
        printf("%c%d", symbols[i].letter, symbols[i].frequency);
    }
}

// Define a function to decompress the compressed data
void decompress(char *input, int length, struct symbol *symbols) {
    int i, j;
    int current_symbol;
    int prev_symbol;

    // Initialize the symbol table with the compressed data
    for (i = 0; i < length; i++) {
        symbols[i].letter = input[i];
        symbols[i].frequency = atoi(input + i + 1);
    }

    // Loop through the input data and decompress it using the symbol table
    for (i = 0; i < length; i++) {
        current_symbol = symbols[i].letter;
        prev_symbol = symbols[i - 1].letter;

        // If the current symbol is not the same as the previous symbol,
        //   use the longer representation of the symbol
        if (current_symbol != prev_symbol) {
            input[i] = current_symbol;
        } else {
            // If the current symbol is the same as the previous symbol,
            //   use the shorter representation of the symbol
            input[i] = 'a' + (current_symbol - 'a');
        }
    }

    // Print the decompressed data
    for (i = 0; i < length; i++) {
        printf("%c", input[i]);
    }
}

int main() {
    char input[] = "Hello World!";
    int length = strlen(input);
    struct symbol symbols[length];

    // Compress the input data
    compress(input, length, symbols);

    // Decompress the compressed data
    decompress(input, length, symbols);

    return 0;
}