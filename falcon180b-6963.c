//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_LENGTH 1000

void print_usage() {
    printf("Usage:./program [input_file] [output_file]\n");
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        print_usage();
        return 1;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error: Unable to open input file.\n");
        return 1;
    }

    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error: Unable to open output file.\n");
        fclose(input_file);
        return 1;
    }

    char input_buffer[MAX_LENGTH];
    char output_buffer[MAX_LENGTH * 3];
    int input_index = 0;
    int output_index = 0;

    while (fgets(input_buffer, MAX_LENGTH, input_file)!= NULL) {
        int input_length = strlen(input_buffer);
        int hex_length = input_length * 3;

        for (int i = 0; i < input_length; i++) {
            char c = tolower(input_buffer[i]);

            if (isxdigit(c)) {
                sprintf(output_buffer + output_index, "%02X", c);
                output_index += 2;
            } else {
                sprintf(output_buffer + output_index, ".");
                output_index++;
            }
        }

        fprintf(output_file, "%s\n", output_buffer);
        output_index = 0;
    }

    fclose(input_file);
    fclose(output_file);

    printf("Conversion complete!\n");

    return 0;
}