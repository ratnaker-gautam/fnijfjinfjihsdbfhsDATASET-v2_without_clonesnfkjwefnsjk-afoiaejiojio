//Code Llama-13B DATASET v1.0 Category: Compression algorithms ; Style: Cryptic
// Cryptic Compression Algorithm

#include <stdio.h>
#include <string.h>

void compress(char *input, char *output) {
    int i, j, k, l;
    char c;
    for (i = 0, j = 0, k = 0, l = 0; i < strlen(input); i++) {
        c = input[i];
        if (c == ' ') {
            output[j++] = ' ';
            k = 0;
        } else {
            if (k == 0) {
                output[j++] = c;
            } else {
                output[j++] = c + k;
            }
            k++;
        }
    }
    output[j] = '\0';
}

void decompress(char *input, char *output) {
    int i, j, k, l;
    char c;
    for (i = 0, j = 0, k = 0, l = 0; i < strlen(input); i++) {
        c = input[i];
        if (c == ' ') {
            output[j++] = ' ';
            k = 0;
        } else {
            if (k == 0) {
                output[j++] = c;
            } else {
                output[j++] = c - k;
            }
            k++;
        }
    }
    output[j] = '\0';
}

int main() {
    char input[] = "Hello, World!";
    char output[100];
    compress(input, output);
    printf("Compressed string: %s\n", output);
    decompress(output, input);
    printf("Decompressed string: %s\n", input);
    return 0;
}