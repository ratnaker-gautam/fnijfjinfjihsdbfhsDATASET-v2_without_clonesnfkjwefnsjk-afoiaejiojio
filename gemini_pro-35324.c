//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CODE_SIZE 255
#define MAX_INPUT_SIZE 1024

typedef struct {
    char *code;
    int size;
} Code;

Code *codes;
int num_codes;

int compare_codes(const void *a, const void *b) {
    Code *code1 = (Code *)a;
    Code *code2 = (Code *)b;

    return strcmp(code1->code, code2->code);
}

void free_codes() {
    for (int i = 0; i < num_codes; i++) {
        free(codes[i].code);
    }
    free(codes);
}

void compress(char *input, int input_size, char **output, int *output_size) {
    int input_index = 0;
    int output_index = 0;

    while (input_index < input_size) {
        int code_index = -1;
        for (int i = 0; i < num_codes; i++) {
            if (strncmp(&input[input_index], codes[i].code, codes[i].size) == 0) {
                code_index = i;
                break;
            }
        }

        if (code_index != -1) {
            output[output_index++] = code_index;
            input_index += codes[code_index].size;
        } else {
            output[output_index++] = input[input_index++];
        }
    }

    *output_size = output_index;
}

void decompress(char *input, int input_size, char **output, int *output_size) {
    int input_index = 0;
    int output_index = 0;

    while (input_index < input_size) {
        int code_index = input[input_index++];

        if (code_index >= 0 && code_index < num_codes) {
            for (int i = 0; i < codes[code_index].size; i++) {
                output[output_index++] = codes[code_index].code[i];
            }
        } else {
            output[output_index++] = code_index;
        }
    }

    *output_size = output_index;
}

int main() {
    char *input = "This is a test string to compress and decompress.";
    int input_size = strlen(input);

    // Create the codebook.
    codes = malloc(MAX_CODE_SIZE * sizeof(Code));
    num_codes = 0;

    for (int i = 0; i < input_size; i++) {
        int code_index = -1;
        for (int j = 0; j < num_codes; j++) {
            if (strncmp(&input[i], codes[j].code, codes[j].size) == 0) {
                code_index = j;
                break;
            }
        }

        if (code_index != -1) {
            codes[code_index].size++;
        } else {
            codes[num_codes].code = malloc(MAX_CODE_SIZE * sizeof(char));
            strncpy(codes[num_codes].code, &input[i], 1);
            codes[num_codes++].size = 1;
        }
    }

    // Sort the codebook by code length.
    qsort(codes, num_codes, sizeof(Code), compare_codes);

    // Compress the input string.
    char *compressed;
    int compressed_size;
    compress(input, input_size, &compressed, &compressed_size);

    // Decompress the compressed string.
    char *decompressed;
    int decompressed_size;
    decompress(compressed, compressed_size, &decompressed, &decompressed_size);

    // Print the original, compressed, and decompressed strings.
    printf("Original: %s\n", input);
    printf("Compressed: ");
    for (int i = 0; i < compressed_size; i++) {
        printf("%d", compressed[i]);
    }
    printf("\n");
    printf("Decompressed: %s\n", decompressed);

    // Free the allocated memory.
    free_codes();
    free(compressed);
    free(decompressed);

    return 0;
}