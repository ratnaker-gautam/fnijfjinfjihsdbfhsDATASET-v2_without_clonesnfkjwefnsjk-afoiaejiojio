//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_CODE_SIZE 32
#define MAX_SYMBOLS 256

typedef struct {
    int symbol;
    char *code;
    int code_size;
} code_t;

typedef struct {
    int size;
    code_t *codes;
} codebook_t;

codebook_t *init_codebook(int num_symbols) {
    codebook_t *codebook = malloc(sizeof(codebook_t));
    codebook->size = num_symbols;
    codebook->codes = malloc(sizeof(code_t) * num_symbols);

    for (int i = 0; i < num_symbols; i++) {
        codebook->codes[i].symbol = i;
        codebook->codes[i].code = NULL;
        codebook->codes[i].code_size = 0;
    }

    return codebook;
}

void free_codebook(codebook_t *codebook) {
    for (int i = 0; i < codebook->size; i++) {
        free(codebook->codes[i].code);
    }

    free(codebook->codes);
    free(codebook);
}

void print_codebook(codebook_t *codebook) {
    for (int i = 0; i < codebook->size; i++) {
        printf("%d: %s\n", codebook->codes[i].symbol, codebook->codes[i].code);
    }
}

codebook_t *build_codebook(const char *input, int num_symbols) {
    // Calculate the frequency of each symbol
    int frequencies[MAX_SYMBOLS] = {0};
    for (int i = 0; i < strlen(input); i++) {
        frequencies[input[i]]++;
    }

    // Sort the symbols by frequency
    int sorted_symbols[MAX_SYMBOLS];
    for (int i = 0; i < num_symbols; i++) {
        int max_frequency = -1;
        int max_frequency_index = -1;

        for (int j = 0; j < MAX_SYMBOLS; j++) {
            if (frequencies[j] > max_frequency && frequencies[j] > 0) {
                max_frequency = frequencies[j];
                max_frequency_index = j;
            }
        }

        sorted_symbols[i] = max_frequency_index;
        frequencies[max_frequency_index] = 0;
    }

    // Build the codebook
    codebook_t *codebook = init_codebook(num_symbols);

    // Initialize the code for the first symbol
    codebook->codes[sorted_symbols[0]].code = malloc(sizeof(char));
    codebook->codes[sorted_symbols[0]].code[0] = '0';
    codebook->codes[sorted_symbols[0]].code_size = 1;

    // Initialize the codes for the remaining symbols
    for (int i = 1; i < num_symbols; i++) {
        // Get the code for the previous symbol
        char *prev_code = codebook->codes[sorted_symbols[i - 1]].code;
        int prev_code_size = codebook->codes[sorted_symbols[i - 1]].code_size;

        // Create a new code for the current symbol
        codebook->codes[sorted_symbols[i]].code = malloc(sizeof(char) * (prev_code_size + 1));
        memcpy(codebook->codes[sorted_symbols[i]].code, prev_code, prev_code_size);
        codebook->codes[sorted_symbols[i]].code[prev_code_size] = '1';
        codebook->codes[sorted_symbols[i]].code_size = prev_code_size + 1;
    }

    return codebook;
}

char *encode(const char *input, codebook_t *codebook) {
    int encoded_length = 0;

    for (int i = 0; i < strlen(input); i++) {
        encoded_length += codebook->codes[input[i]].code_size;
    }

    char *encoded = malloc(sizeof(char) * (encoded_length + 1));
    encoded[encoded_length] = '\0';

    int encoded_index = 0;

    for (int i = 0; i < strlen(input); i++) {
        char *code = codebook->codes[input[i]].code;
        int code_size = codebook->codes[input[i]].code_size;

        for (int j = 0; j < code_size; j++) {
            encoded[encoded_index++] = code[j];
        }
    }

    return encoded;
}

char *decode(const char *encoded, codebook_t *codebook) {
    int decoded_length = strlen(encoded);
    char *decoded = malloc(sizeof(char) * (decoded_length + 1));
    decoded[decoded_length] = '\0';

    int decoded_index = 0;

    int symbol_index = 0;

    for (int i = 0; i < strlen(encoded); i++) {
        int bit = encoded[i] - '0';

        if (bit == 0) {
            decoded[decoded_index++] = codebook->codes[symbol_index].symbol;
            symbol_index = 0;
        } else {
            symbol_index = symbol_index * 2 + 1;
        }
    }

    return decoded;
}

int main() {
    // Get the input string
    char input[] = "ABRACADABRA!";

    // Build the codebook
    codebook_t *codebook = build_codebook(input, strlen(input));

    // Encode the input string
    char *encoded = encode(input, codebook);

    // Print the encoded string
    printf("Encoded: %s\n", encoded);

    // Decode the encoded string
    char *decoded = decode(encoded, codebook);

    // Print the decoded string
    printf("Decoded: %s\n", decoded);

    // Free the codebook
    free_codebook(codebook);

    // Free the encoded and decoded strings
    free(encoded);
    free(decoded);

    return 0;
}