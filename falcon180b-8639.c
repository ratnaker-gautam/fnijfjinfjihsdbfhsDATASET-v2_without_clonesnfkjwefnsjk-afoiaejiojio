//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define KEY_SIZE 16

void encrypt_file(FILE *input_file, FILE *output_file, char *key);

int main(int argc, char *argv[]) {
    if (argc!= 4) {
        printf("Usage: %s input_file output_file key\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "rb");
    if (input_file == NULL) {
        printf("Error opening input file\n");
        return 1;
    }

    FILE *output_file = fopen(argv[2], "wb");
    if (output_file == NULL) {
        printf("Error opening output file\n");
        fclose(input_file);
        return 1;
    }

    char *key = argv[3];

    encrypt_file(input_file, output_file, key);

    fclose(input_file);
    fclose(output_file);

    return 0;
}

void encrypt_file(FILE *input_file, FILE *output_file, char *key) {
    char input_buffer[1024];
    char output_buffer[1024];

    while (fread(input_buffer, 1, 1024, input_file) > 0) {
        int input_buffer_size = strlen(input_buffer);
        int key_index = 0;

        for (int i = 0; i < input_buffer_size; i++) {
            char c = toupper(input_buffer[i]);

            if (isalpha(c)) {
                c = (c - 'A' + key_index) % 26 + 'A';
            }

            output_buffer[i] = c;

            key_index = (key_index + 1) % KEY_SIZE;
        }

        fwrite(output_buffer, 1, input_buffer_size, output_file);
    }
}