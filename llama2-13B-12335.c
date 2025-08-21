//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 1024
#define BUFFER_SIZE 64

typedef struct {
    char *text;
    int len;
} string_t;

void compress(string_t *str) {
    int i, j, k, len = str->len;
    char *text = str->text;
    char buffer[BUFFER_SIZE];

    // Step 1: Find repeated characters
    for (i = 0; i < len; i++) {
        char curr = text[i];
        int count = 1;
        for (j = i + 1; j < len; j++) {
            if (text[j] == curr) {
                count++;
            } else {
                break;
            }
        }
        if (count > 1) {
            // Replace repeated character with a single symbol
            text[i] = curr + '0' + count - 1;
        }
    }

    // Step 2: Find runs of identical characters
    for (i = 0; i < len; i++) {
        char curr = text[i];
        int count = 1;
        for (j = i + 1; j < len; j++) {
            if (text[j] == curr) {
                count++;
            } else {
                break;
            }
        }
        if (count > 1) {
            // Replace run of identical characters with a single symbol
            text[i] = curr + '0' + count - 1;
        }
    }

    // Step 3: Compress remaining characters
    for (i = 0; i < len; i++) {
        char curr = text[i];
        if (isalpha(curr)) {
            // Convert uppercase letters to lowercase
            curr = tolower(curr);
            // Replace letter with its index in the alphabet
            text[i] = 'a' + (curr - 'A');
        }
    }

    // Step 4: Output compressed string
    for (i = 0; i < len; i++) {
        buffer[i] = text[i];
    }
    str->text = buffer;
    str->len = len;
}

int main() {
    string_t str = {"Hello World"};
    compress(&str);
    printf("Compressed string: %s\n", str.text);
    return 0;
}