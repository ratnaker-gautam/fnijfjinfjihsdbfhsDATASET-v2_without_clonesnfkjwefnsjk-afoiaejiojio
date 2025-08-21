//MISTRAL-7B DATASET v1.0 Category: Compression algorithms ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>

#define BUFFER_SIZE 256

void compress(unsigned char *input, unsigned char *output, int length) {
    int i = 0;
    int count = 1;

    while (i < length) {
        if (input[i] == input[i + 1]) {
            count++;
        } else {
            output[i] = input[i];
            if (count > 1) {
                putchar(count + '0');
                count = 1;
            }
        }
        i++;
    }

    if (count > 1) {
        putchar(count + '0');
    }
}

int main(int argc, char *argv[]) {
    FILE *inputFile, *outputFile;
    unsigned char buffer[BUFFER_SIZE];
    unsigned char compressedBuffer[BUFFER_SIZE];
    int length;

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    inputFile = fopen(argv[1], "rb");
    if (!inputFile) {
        perror("Error opening input file");
        return 1;
    }

    outputFile = fopen(argv[2], "wb");
    if (!outputFile) {
        perror("Error opening output file");
        fclose(inputFile);
        return 1;
    }

    fread(buffer, 1, BUFFER_SIZE, inputFile);
    length = feof(inputFile) ? ftell(inputFile) : BUFFER_SIZE;

    compress(buffer, compressedBuffer, length);

    fwrite(compressedBuffer, 1, length, outputFile);
    fclose(inputFile);
    fclose(outputFile);

    return 0;
}