//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 1024

// Structure to store the compressed data
typedef struct {
    char *data;
    int len;
} compressed_data_t;

// Function to compress the data
compressed_data_t* compress(char *data, int len) {
    // Step 1: Convert the data to uppercase
    for (int i = 0; i < len; i++) {
        data[i] = toupper(data[i]);
    }

    // Step 2: Remove consecutive duplicates
    int dup_len = 0;
    for (int i = 0; i < len; i++) {
        if (data[i] == data[i - dup_len]) {
            dup_len++;
            if (dup_len > 2) {
                data[i] = '\0';
            }
        } else {
            dup_len = 0;
        }
    }

    // Step 3: Replace runs of identical characters with a single character
    int run_len = 0;
    for (int i = 0; i < len; i++) {
        if (data[i] == data[i - run_len]) {
            run_len++;
            if (run_len > 2) {
                data[i] = '!';
            }
        } else {
            run_len = 0;
        }
    }

    // Step 4: Store the compressed data
    compressed_data_t *cd = malloc(sizeof(compressed_data_t));
    cd->data = data;
    cd->len = len - dup_len - run_len;
    return cd;
}

// Function to decompress the data
char* decompress(compressed_data_t *cd) {
    // Step 1: Convert the compressed data to lowercase
    for (int i = 0; i < cd->len; i++) {
        cd->data[i] = tolower(cd->data[i]);
    }

    // Step 2: Replace the single character with the run of identical characters
    for (int i = 0; i < cd->len; i++) {
        if (cd->data[i] == '!') {
            int j = 0;
            while (cd->data[i + j] == cd->data[i]) {
                j++;
            }
            cd->data[i] = cd->data[i + j - 1];
            i += j - 1;
        }
    }

    // Step 3: Return the decompressed data
    char *decompressed = malloc(cd->len + 1);
    strcpy(decompressed, cd->data);
    return decompressed;
}

int main() {
    char data[] = "Hello World!";
    int len = strlen(data);

    // Compress the data
    compressed_data_t *cd = compress(data, len);

    // Decompress the data
    char *decompressed = decompress(cd);

    // Print the original and decompressed data
    printf("Original: %s\n", data);
    printf("Decompressed: %s\n", decompressed);

    return 0;
}