//Falcon2-11B DATASET v1.0 Category: Compression algorithms ; Style: happy
#include <stdio.h>
#include <string.h>

// Compression function
void compress(char* input, char* output, int size) {
    int count[256] = {0};
    char buf[256];
    int i, j, k;

    for (i = 0; i < size; i++) {
        count[input[i]]++;
    }

    for (i = 0; i < size; i++) {
        buf[count[input[i]]] = input[i];
        count[input[i]]++;
    }

    for (i = 0; i < size; i++) {
        output[i] = buf[i];
    }
}

// Decompression function
void decompress(char* input, char* output, int size) {
    int count[256] = {0};
    char buf[256];
    int i, j, k;

    for (i = 0; i < size; i++) {
        count[input[i]]++;
    }

    for (i = 0; i < size; i++) {
        buf[count[input[i]]] = input[i];
        count[input[i]]++;
    }

    for (i = 0; i < size; i++) {
        output[i] = buf[i];
    }
}

int main() {
    char input[] = "This is a test string";
    char output[strlen(input) * 2];
    int size = strlen(input);

    compress(input, output, size);
    printf("Compressed string: %s\n", output);

    decompress(output, input, size);
    printf("Decompressed string: %s\n", input);

    return 0;
}