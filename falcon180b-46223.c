//Falcon-180B DATASET v1.0 Category: Compression algorithms ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// function to compress the given string
char* compress(char* str) {
    int len = strlen(str);
    char* compressed = malloc(len + 1);
    compressed[0] = '\0';
    char* ptr = str;
    char* cptr = compressed;

    while (*ptr) {
        int count = 1;
        while (ptr[count] == ptr[0]) {
            count++;
        }
        sprintf(cptr, "%d%c", count, ptr[0]);
        cptr += strlen(cptr);
        ptr += count;
    }
    return compressed;
}

// function to decompress the given string
char* decompress(char* str) {
    int len = strlen(str);
    char* decompressed = malloc(len + 1);
    decompressed[0] = '\0';
    char* ptr = str;
    char* dptr = decompressed;

    while (*ptr) {
        int count = 0;
        sscanf(ptr, "%d%c", &count, &ptr[count]);
        while (count--) {
            strcat(dptr, ptr[0]);
        }
        dptr += strlen(dptr);
        ptr += strlen(ptr);
    }
    return decompressed;
}

int main() {
    char* input = "aaabbbbbcccc";
    char* compressed = compress(input);
    printf("Compressed string: %s\n", compressed);

    char* decompressed = decompress(compressed);
    printf("Decompressed string: %s\n", decompressed);

    return 0;
}