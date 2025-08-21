//MISTRAL-7B DATASET v1.0 Category: Compression algorithms ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
    char symbol;
    int frequency;
} Symbol;

void compress_love_letter(char *input, char *output) {
    int input_length = strlen(input);
    int alphabet_size = 26; // Assuming lowercase letters only

    Symbol symbols[alphabet_size];

    // Initialize symbol frequencies
    for (int i = 0; i < alphabet_size; i++) {
        symbols[i].symbol = 'a' + i;
        symbols[i].frequency = 0;
    }

    // Calculate symbol frequencies
    for (int i = 0; i < input_length; i++) {
        symbols[input[i] - 'a'].frequency++;
    }

    // Encode symbols with their minimum frequencies
    int current_position = 0;
    for (int i = 0; i < alphabet_size; i++) {
        if (symbols[i].frequency == 0) continue;

        output[current_position++] = symbols[i].symbol;
        output[current_position++] = (char) (symbols[i].frequency / 2);
    }

    // Handle any remaining input characters
    if (current_position < strlen(input)) {
        output[current_position++] = '!';
        output[current_position++] = input[input_length - (current_position - strlen(input))];
    }

    output[current_position] = '\0';
}

void expand_love_letter(char *input, char *output) {
    int input_length = strlen(input);

    for (int i = 0; i < input_length; i += 2) {
        char symbol = input[i];
        int frequency = input[i + 1];

        for (int j = 0; j < frequency; j++) {
            output[strlen(output)] = symbol;
        }
    }

    output[strlen(output)] = '\0';
}

int main() {
    char input[100] = "roses are red, violets are blue, my love is true";
    char output[200] = {0};

    compress_love_letter(input, output);
    printf("Compressed output: %s\n", output);

    char expanded_output[200] = {0};
    expand_love_letter(output, expanded_output);
    printf("Expanded output: %s\n", expanded_output);

    return 0;
}