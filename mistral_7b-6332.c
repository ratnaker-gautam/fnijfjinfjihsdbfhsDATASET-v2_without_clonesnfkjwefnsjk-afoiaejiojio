//MISTRAL-7B DATASET v1.0 Category: Compression algorithms ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_CHAR 255
#define BUFFER_SIZE 1024

void compress(const char *input, char *output) {
    char buf[BUFFER_SIZE];
    char *ptr = buf;
    int count = 1;

    while (*input) {
        if (*input == *ptr || !ptr) {
            if (ptr) {
                if (count > 1)
                    *output++ = count;
                *output++ = *ptr++;
                count = 1;
            } else {
                *output++ = *input;
            }
        } else {
            if (count > 1) {
                *output++ = count;
                count = 1;
            }
            ptr = &*input++;
        }

        if (ptr - buf >= BUFFER_SIZE - sizeof(char)) {
            fwrite(buf, sizeof(char), ptr - buf, stdout);
            memset(buf, 0, sizeof(buf));
            ptr = buf;
        }
    }

    if (count > 1) {
        *output++ = count;
    }
    fwrite(buf, sizeof(char), ptr - buf, stdout);
}

void decompress(const char *input, char *output) {
    char *ptr = output;
    int count;

    while (*input) {
        if (*input >= '0' && *input <= '9') {
            count = *input++ - '0';
            while (count--)
                *output++ = *input++;
        } else {
            *output++ = *input++;
        }
    }
}

int main() {
    char input[MAX_CHAR] = "AABBBCCCCDDDEEEE";
    char output[MAX_CHAR] = { 0 };

    compress(input, output);
    printf("Compressed data: ");
    fwrite(output, sizeof(char), sizeof(output) - 1, stdout);
    printf("\n");

    memset(output, 0, sizeof(output));
    compress(input, output);
    printf("Decompressed data: ");
    decompress(output, stdout);
    printf("\n");

    return 0;
}