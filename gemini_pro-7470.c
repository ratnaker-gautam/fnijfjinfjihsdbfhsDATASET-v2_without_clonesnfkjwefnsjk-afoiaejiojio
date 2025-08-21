//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CODE_LEN 16

typedef struct {
    unsigned char code;
    char *symbol;
} Code;

typedef struct {
    char *input;
    int input_len;
    Code *codes;
    int num_codes;
} Compressor;

Compressor *create_compressor(char *input, int input_len) {
    Compressor *compressor = malloc(sizeof(Compressor));
    compressor->input = input;
    compressor->input_len = input_len;
    compressor->codes = NULL;
    compressor->num_codes = 0;
    return compressor;
}

void free_compressor(Compressor *compressor) {
    free(compressor->input);
    free(compressor->codes);
    free(compressor);
}

void add_code(Compressor *compressor, unsigned char code, char *symbol) {
    compressor->codes = realloc(compressor->codes, (compressor->num_codes + 1) * sizeof(Code));
    compressor->codes[compressor->num_codes].code = code;
    compressor->codes[compressor->num_codes].symbol = symbol;
    compressor->num_codes++;
}

char *compress(Compressor *compressor) {
    char *output = malloc(compressor->input_len + 1);
    int output_len = 0;
    int i;
    for (i = 0; i < compressor->input_len; i++) {
        int j;
        for (j = 0; j < compressor->num_codes; j++) {
            if (compressor->input[i] == compressor->codes[j].symbol[0]) {
                output[output_len++] = compressor->codes[j].code;
                break;
            }
        }
    }
    output[output_len] = '\0';
    return output;
}

char *decompress(Compressor *compressor, char *input, int input_len) {
    char *output = malloc(compressor->input_len + 1);
    int output_len = 0;
    int i;
    for (i = 0; i < input_len; i++) {
        int j;
        for (j = 0; j < compressor->num_codes; j++) {
            if (input[i] == compressor->codes[j].code) {
                output[output_len++] = compressor->codes[j].symbol[0];
                break;
            }
        }
    }
    output[output_len] = '\0';
    return output;
}

int main() {
    char *input = "Hello, world!";
    int input_len = strlen(input);

    Compressor *compressor = create_compressor(input, input_len);

    add_code(compressor, 0, "H");
    add_code(compressor, 1, "e");
    add_code(compressor, 2, "l");
    add_code(compressor, 3, "o");
    add_code(compressor, 4, ",");
    add_code(compressor, 5, "w");
    add_code(compressor, 6, "r");
    add_code(compressor, 7, "d");
    add_code(compressor, 8, "!");

    char *compressed = compress(compressor);
    int compressed_len = strlen(compressed);

    printf("Original input: %s (%d bytes)\n", input, input_len);
    printf("Compressed output: %s (%d bytes)\n", compressed, compressed_len);

    char *decompressed = decompress(compressor, compressed, compressed_len);
    int decompressed_len = strlen(decompressed);

    printf("Decompressed output: %s (%d bytes)\n", decompressed, decompressed_len);

    free_compressor(compressor);
    free(compressed);
    free(decompressed);

    return 0;
}