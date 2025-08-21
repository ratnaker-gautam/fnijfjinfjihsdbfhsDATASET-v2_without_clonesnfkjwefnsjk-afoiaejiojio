//Code Llama-13B DATASET v1.0 Category: Compression algorithms ; Style: safe
// Unique C Compression Algorithm Example Program in Safe Style

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Compression function
void compress(char *src, char *dst, int src_len) {
    int i, j;
    char c;
    for (i = 0, j = 0; i < src_len; i++) {
        c = src[i];
        if (c == src[i + 1]) {
            dst[j++] = c;
            dst[j++] = '0';
            dst[j++] = '0';
        } else {
            dst[j++] = c;
        }
    }
}

// Decompression function
void decompress(char *src, char *dst, int src_len) {
    int i, j;
    char c;
    for (i = 0, j = 0; i < src_len; i++) {
        c = src[i];
        if (c == '0') {
            dst[j++] = src[i + 1];
            i++;
        } else {
            dst[j++] = c;
        }
    }
}

int main() {
    char src[] = "ABBCCDDD";
    char dst[100];
    int src_len = strlen(src);

    // Compress the source string
    compress(src, dst, src_len);

    // Print the compressed string
    printf("Compressed string: %s\n", dst);

    // Decompress the compressed string
    decompress(dst, src, src_len);

    // Print the decompressed string
    printf("Decompressed string: %s\n", src);

    return 0;
}