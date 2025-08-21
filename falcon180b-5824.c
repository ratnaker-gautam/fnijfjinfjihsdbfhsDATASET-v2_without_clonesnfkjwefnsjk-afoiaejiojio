//Falcon-180B DATASET v1.0 Category: Compression algorithms ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 1000000

void generate_random_data(char *data, int size) {
    for (int i = 0; i < size; i++) {
        data[i] = rand() % 256;
    }
}

void compress_data(char *input_data, int input_size, char *output_data, int *output_size) {
    int i = 0;
    int j = 0;
    int count = 1;

    while (i < input_size) {
        if (i + count < input_size && input_data[i] == input_data[i + count]) {
            count++;
        } else {
            output_data[j++] = input_data[i++];
            if (count > 1) {
                sprintf(output_data + j, "%d", count);
                j += strlen(output_data + j);
            }
            count = 1;
        }
    }

    if (count > 1) {
        sprintf(output_data + j, "%d", count);
        j += strlen(output_data + j);
    }

    *output_size = j;
}

void decompress_data(char *input_data, int input_size, char *output_data, int output_size) {
    int i = 0;
    int j = 0;

    while (i < input_size && j < output_size) {
        if (isdigit(input_data[i])) {
            int count = input_data[i] - '0';
            i++;
            while (i < input_size && isdigit(input_data[i])) {
                count = count * 10 + input_data[i] - '0';
                i++;
            }
            while (count > 0 && j < output_size) {
                output_data[j++] = input_data[i++];
                count--;
            }
        } else {
            output_data[j++] = input_data[i++];
        }
    }
}

int main() {
    char input_data[MAX_SIZE];
    char compressed_data[MAX_SIZE];
    char decompressed_data[MAX_SIZE];
    int input_size, compressed_size, decompressed_size;

    generate_random_data(input_data, MAX_SIZE);
    compress_data(input_data, MAX_SIZE, compressed_data, &compressed_size);
    decompress_data(compressed_data, compressed_size, decompressed_data, MAX_SIZE);

    printf("Input data: %s\n", input_data);
    printf("Compressed data: %s\n", compressed_data);
    printf("Decompressed data: %s\n", decompressed_data);

    return 0;
}