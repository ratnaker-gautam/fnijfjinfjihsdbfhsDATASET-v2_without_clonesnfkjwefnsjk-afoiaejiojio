//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 1000
#define MAX_OUTPUT_LENGTH (MAX_INPUT_LENGTH * 8)

void convert(char* input, char* output) {
    int input_length = strlen(input);
    int output_index = 0;
    for (int i = 0; i < input_length; i++) {
        if (isdigit(input[i])) {
            output[output_index] = input[i] - '0';
            output_index++;
        } else if (input[i] == 'A' || input[i] == 'a') {
            output[output_index] = 10;
            output_index++;
        } else if (input[i] == 'B' || input[i] == 'b') {
            output[output_index] = 11;
            output_index++;
        } else {
            printf("Invalid input character: %c\n", input[i]);
            exit(1);
        }
    }
    output[output_index] = '\0';
}

int main(int argc, char* argv[]) {
    if (argc!= 3) {
        printf("Usage:./binary_converter input_file output_file\n");
        return 1;
    }

    FILE* input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error opening input file: %s\n", argv[1]);
        return 1;
    }

    char input[MAX_INPUT_LENGTH];
    fgets(input, MAX_INPUT_LENGTH, input_file);
    fclose(input_file);

    char output[MAX_OUTPUT_LENGTH];
    convert(input, output);

    FILE* output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error opening output file: %s\n", argv[2]);
        return 1;
    }

    fprintf(output_file, "%s", output);
    fclose(output_file);

    printf("Conversion successful!\n");
    return 0;
}