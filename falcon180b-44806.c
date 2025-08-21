//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WATERMARK_SIZE 32
#define WATERMARK_VALUE 0xDEADBEEF

void watermark(FILE *input_file, FILE *output_file) {
    char watermark[WATERMARK_SIZE];
    memset(watermark, WATERMARK_VALUE, WATERMARK_SIZE);
    fwrite(watermark, WATERMARK_SIZE, 1, output_file);
}

void unwatermark(FILE *input_file, FILE *output_file) {
    char watermark[WATERMARK_SIZE];
    fread(watermark, WATERMARK_SIZE, 1, input_file);
    if (memcmp(watermark, WATERMARK_VALUE, WATERMARK_SIZE) == 0) {
        fwrite(watermark, WATERMARK_SIZE, 1, output_file);
    }
}

int main(int argc, char **argv) {
    if (argc!= 3) {
        printf("Usage: %s input_file output_file\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "rb");
    if (input_file == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    FILE *output_file = fopen(argv[2], "wb");
    if (output_file == NULL) {
        printf("Error: could not open output file.\n");
        fclose(input_file);
        return 1;
    }

    char buffer[4096];
    size_t bytes_read;
    while ((bytes_read = fread(buffer, 1, sizeof(buffer), input_file)) > 0) {
        fwrite(buffer, 1, bytes_read, output_file);
    }

    fclose(input_file);
    fclose(output_file);

    return 0;
}