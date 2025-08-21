//Falcon-180B DATASET v1.0 Category: Compression algorithms ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CODE_SIZE 4096
#define MAX_CODE_TABLE_SIZE 1024
#define MAX_INPUT_SIZE 4096

typedef struct {
    int code;
    int freq;
} CodeTable;

int main(void) {
    char input[MAX_INPUT_SIZE];
    char output[MAX_INPUT_SIZE + 12];
    int input_size = 0, output_size = 0;
    CodeTable code_table[MAX_CODE_TABLE_SIZE];
    int code_table_size = 0;
    int i, j, k, code, freq;
    int max_freq = 0;
    int max_code = 0;

    // Read input
    printf("Enter input: ");
    fgets(input, MAX_INPUT_SIZE, stdin);
    input_size = strlen(input);

    // Build code table
    for (i = 0; i < input_size; i++) {
        freq = 0;
        for (j = 0; j < i; j++) {
            if (input[j] == input[i]) {
                freq++;
            }
        }
        code_table[code_table_size].code = (char)i;
        code_table[code_table_size].freq = freq;
        code_table_size++;
    }

    // Sort code table by frequency
    for (i = 0; i < code_table_size - 1; i++) {
        for (j = i + 1; j < code_table_size; j++) {
            if (code_table[j].freq > code_table[i].freq) {
                CodeTable temp = code_table[i];
                code_table[i] = code_table[j];
                code_table[j] = temp;
            }
        }
    }

    // Assign codes to symbols
    max_freq = code_table[0].freq;
    for (i = 0; i < code_table_size; i++) {
        if (code_table[i].freq == max_freq) {
            max_code = code_table[i].code;
        }
    }
    code = max_code;
    for (i = 0; i < code_table_size; i++) {
        if (code_table[i].freq == max_freq) {
            output[output_size++] = (char)code;
            code_table[i].code = code++;
        } else {
            output[output_size++] = (char)code_table[i].code;
            code_table[i].code = code++;
        }
    }

    // Write output
    printf("Compressed input: %s\n", output);

    return 0;
}