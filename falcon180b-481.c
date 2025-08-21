//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: systematic
#include <stdio.h>
#include <stdlib.h>

#define MAX_LENGTH 1000

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error: Could not open output file.\n");
        fclose(input_file);
        return 1;
    }

    char input_buffer[MAX_LENGTH];
    char output_buffer[MAX_LENGTH];

    while (fgets(input_buffer, MAX_LENGTH, input_file)!= NULL) {
        char *input_ptr = input_buffer;
        char *output_ptr = output_buffer;

        while (*input_ptr!= '\0') {
            if (*input_ptr == '\\') {
                input_ptr++;
                if (*input_ptr == '\0') {
                    break;
                }

                switch (*input_ptr) {
                    case 'n':
                        *output_ptr++ = '\n';
                        break;
                    case 't':
                        *output_ptr++ = '\t';
                        break;
                    case '\\':
                        *output_ptr++ = '\\';
                        break;
                    case '\'':
                        *output_ptr++ = '\'';
                        break;
                    case '"':
                        *output_ptr++ = '\"';
                        break;
                    default:
                        *output_ptr++ = *input_ptr;
                        break;
                }
            } else {
                *output_ptr++ = *input_ptr;
            }

            input_ptr++;
        }

        *output_ptr = '\0';
        fputs(output_buffer, output_file);
    }

    fclose(input_file);
    fclose(output_file);

    return 0;
}