//Code Llama-13B DATASET v1.0 Category: Compression algorithms ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

void compress(char* input_file, char* output_file) {
    FILE* input = fopen(input_file, "r");
    FILE* output = fopen(output_file, "w");

    char buffer[BUFFER_SIZE];
    int bytes_read;
    int bytes_written = 0;

    while ((bytes_read = fread(buffer, 1, BUFFER_SIZE, input)) > 0) {
        for (int i = 0; i < bytes_read; i++) {
            if (buffer[i] == ' ') {
                fwrite("_", 1, 1, output);
                bytes_written++;
            } else {
                fwrite(&buffer[i], 1, 1, output);
                bytes_written++;
            }
        }
    }

    fclose(input);
    fclose(output);
}

void decompress(char* input_file, char* output_file) {
    FILE* input = fopen(input_file, "r");
    FILE* output = fopen(output_file, "w");

    char buffer[BUFFER_SIZE];
    int bytes_read;
    int bytes_written = 0;

    while ((bytes_read = fread(buffer, 1, BUFFER_SIZE, input)) > 0) {
        for (int i = 0; i < bytes_read; i++) {
            if (buffer[i] == '_') {
                fwrite(" ", 1, 1, output);
                bytes_written++;
            } else {
                fwrite(&buffer[i], 1, 1, output);
                bytes_written++;
            }
        }
    }

    fclose(input);
    fclose(output);
}

int main() {
    char input_file[] = "input.txt";
    char output_file[] = "output.txt";

    compress(input_file, output_file);
    decompress(output_file, input_file);

    return 0;
}