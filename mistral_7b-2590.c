//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: statistical
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>

#define ALPHABET_SIZE 26

// Function to find the index of a character in alphabet
int char_index(char c) {
    if (isalpha(c))
        return tolower(c) - 'a';
    else
        return -1;
}

// Function to initialize the frequency array
void init_frequency(int freq[ALPHABET_SIZE]) {
    for (int i = 0; i < ALPHABET_SIZE; i++)
        freq[i] = 0;
}

// Function to update the frequency array with the given character
void update_frequency(int freq[ALPHABET_SIZE], char c) {
    if (isalpha(c))
        freq[char_index(c)]++;
}

// Function to print the frequency distribution
void print_frequency(int freq[ALPHABET_SIZE]) {
    printf("\nFrequency Distribution:\n");
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (freq[i] > 0) {
            printf("%c : %d\n", 'a' + i, freq[i]);
        }
    }
}

// Function to read the input text and process it
void process_input(char *input, int freq[ALPHABET_SIZE]) {
    int length = strlen(input);
    for (int i = 0; i < length; i++) {
        update_frequency(freq, input[i]);
    }
}

// Main function to call all the functions
int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage : %s <text_file>\n", argv[0]);
        return 1;
    }

    // Allocate memory for the frequency array
    int freq[ALPHABET_SIZE];
    init_frequency(freq);

    // Read the input file and process it
    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error : Unable to open the file %s\n", argv[1]);
        return 1;
    }

    char input[1024];
    while (fgets(input, sizeof(input), fp) != NULL) {
        process_input(input, freq);
    }

    fclose(fp);

    // Print the frequency distribution
    print_frequency(freq);

    return 0;
}