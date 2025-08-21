//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: watermark input_file output_file\n");
        return 1;
    }

    FILE *input_file = fopen(argv[1], "rb");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    FILE *output_file = fopen(argv[2], "wb");
    if (output_file == NULL) {
        printf("Error opening output file.\n");
        fclose(input_file);
        return 1;
    }

    unsigned char input_buffer[MAX_SIZE];
    unsigned char output_buffer[MAX_SIZE];
    int input_size = 0;
    int output_size = 0;

    while ((input_size = fread(input_buffer, 1, MAX_SIZE, input_file)) > 0) {
        int watermark_size = MAX_SIZE - input_size;
        for (int i = 0; i < watermark_size; i++) {
            output_buffer[i] = 0x00;
        }
        for (int i = 0; i < input_size; i++) {
            output_buffer[i] = input_buffer[i];
        }
        output_buffer[input_size] = 0xFF;
        fwrite(output_buffer, 1, MAX_SIZE, output_file);
        output_size += MAX_SIZE;
    }

    fclose(input_file);
    fclose(output_file);

    printf("Watermarking completed successfully.\n");
    printf("Input file size: %d bytes\n", input_size);
    printf("Output file size: %d bytes\n", output_size);

    return 0;
}