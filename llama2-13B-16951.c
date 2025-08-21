//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

// Structure to store the compressed data
typedef struct {
    char *data;
    int len;
} compressed_data_t;

// Function to compress the data
compressed_data_t* compress(const char *data, int len) {
    // Step 1: Replace repeated characters with a single character
    char *new_data = (char*) malloc(len + 1);
    int i = 0, j = 0;
    while (i < len) {
        if (j == 0) {
            new_data[j] = data[i];
            j++;
        } else if (data[i] == new_data[j - 1]) {
            new_data[j] = new_data[j - 1];
            j++;
        } else {
            new_data[j] = data[i];
            j++;
        }
        i++;
    }

    // Step 2: Replace runs of identical characters with a single character
    int run_len = 1;
    while (run_len < len - 1) {
        if (new_data[j] == new_data[j + run_len]) {
            run_len++;
            while (run_len < len - 1 && new_data[j + run_len] == new_data[j + run_len - 1]) {
                run_len++;
            }
            new_data[j] = new_data[j + run_len - 1];
            j += run_len - 1;
        } else {
            j++;
        }
    }

    // Step 3: Store the compressed data
    compressed_data_t *cd = (compressed_data_t*) malloc(sizeof(compressed_data_t));
    cd->data = new_data;
    cd->len = j;

    return cd;
}

// Function to decompress the data
char* decompress(const compressed_data_t *cd) {
    char *new_data = (char*) malloc(cd->len);
    int i = 0;
    for (int j = 0; j < cd->len; j++) {
        if (cd->data[j] == 'x') {
            new_data[i] = cd->data[j + 1];
            i++;
        } else {
            new_data[i] = cd->data[j];
        }
    }
    return new_data;
}

int main() {
    char input[] = "Hello World!";
    int len = strlen(input);
    compressed_data_t *cd = compress(input, len);
    char *output = decompress(cd);
    printf("%s\n", output);
    free(output);
    free(cd);
    return 0;
}