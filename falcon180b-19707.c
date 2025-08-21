//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int main(int argc, char* argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    FILE* input_file = fopen(argv[1], "rb");
    if (input_file == NULL) {
        printf("Error: Cannot open input file.\n");
        return 1;
    }

    FILE* output_file = fopen(argv[2], "wb");
    if (output_file == NULL) {
        printf("Error: Cannot open output file.\n");
        fclose(input_file);
        return 1;
    }

    char input_buffer[1024];
    char output_buffer[1024];
    int input_buffer_size = 0;
    int output_buffer_size = 0;

    while (fgets(input_buffer + input_buffer_size, sizeof(input_buffer) - input_buffer_size, input_file)!= NULL) {
        input_buffer_size += strlen(input_buffer + input_buffer_size);
    }

    fseek(input_file, 0, SEEK_SET);

    while (fgets(input_buffer, sizeof(input_buffer), input_file)!= NULL) {
        for (int i = 0; i < strlen(input_buffer); i++) {
            output_buffer[output_buffer_size++] = tolower(input_buffer[i]);
        }
    }

    output_buffer[output_buffer_size++] = '\0';

    fwrite(output_buffer, sizeof(char), output_buffer_size, output_file);

    fclose(input_file);
    fclose(output_file);

    printf("File encryption completed successfully!\n");

    return 0;
}