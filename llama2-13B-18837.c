//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 1024
#define BUF_SIZE 64

// Structure to store the compressed data
typedef struct {
    int len;
    char *data;
} compressed_data_t;

// Function to compress the data
compressed_data_t* compress(char *data, int len) {
    // Step 1: Remove all consecutive duplicates
    int i, j, k;
    char *p = data;
    char dup[2] = {'\0'};
    for (i = 0; i < len; i++) {
        if (p[i] == p[i + 1]) {
            // Remove the duplicate
            memmove(p + i, p + i + 1, len - i);
            len--;
        } else {
            dup[0] = p[i];
            dup[1] = p[i + 1];
            p[i] = dup[0];
            p[i + 1] = dup[1];
        }
    }

    // Step 2: Replace runs of identical characters with a single character
    int run_len = 0;
    char run_char = '\0';
    for (i = 0; i < len; i++) {
        if (run_len > 0) {
            if (data[i] == run_char) {
                run_len++;
            } else {
                // Replace the run with a single character
                data[i] = run_char;
                run_len = 1;
            }
        } else if (data[i] == run_char) {
            run_len = 1;
        }
    }

    // Step 3: Compress the remaining runs of identical characters
    for (i = 0; i < len; i++) {
        if (run_len > 0) {
            // Find the next run of identical characters
            j = i + 1;
            while (j < len && data[j] == data[i]) {
                j++;
            }
            // Compress the run
            data[i] = data[j - 1];
            run_len++;
            i = j - 1;
        }
    }

    // Step 4: Store the compressed data
    compressed_data_t *cd = (compressed_data_t*) malloc(sizeof(compressed_data_t));
    cd->len = len;
    cd->data = (char*) malloc(len + 1);
    memcpy(cd->data, data, len + 1);

    return cd;
}

// Function to decompress the data
char* decompress(compressed_data_t *cd) {
    int i, j;
    char *data = cd->data;
    int len = cd->len;

    // Step 1: Remove the compression markers
    for (i = 0; i < len; i++) {
        if (data[i] == '\0') {
            // Remove the marker
            data[i] = ' ';
        }
    }

    // Step 2: Uncompress the runs of identical characters
    for (i = 0; i < len; i++) {
        if (data[i] != '\0') {
            j = i + 1;
            while (j < len && data[j] == data[i]) {
                j++;
            }
            // Uncompress the run
            data[i] = data[j - 1];
            i = j - 1;
        }
    }

    // Step 3: Return the decompressed data
    char *decompressed = (char*) malloc(len + 1);
    memcpy(decompressed, data, len + 1);
    free(cd->data);
    free(cd);
    return decompressed;
}

int main() {
    char input[] = "Hello World!";
    int len = strlen(input);
    compressed_data_t *cd = compress(input, len);
    char *decompressed = decompress(cd);
    printf("Original: %s\n", input);
    printf("Compressed: %s\n", cd->data);
    printf("Decompressed: %s\n", decompressed);
    free(decompressed);
    free(cd->data);
    free(cd);
    return 0;
}