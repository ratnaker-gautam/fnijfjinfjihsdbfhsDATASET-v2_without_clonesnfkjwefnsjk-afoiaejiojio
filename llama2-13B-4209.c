//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LEN 1024
#define MAGIC_NUMBER 0xBADF00D

void compress(char *input, int len);
void decompress(char *input, int len);

int main() {
    char input[] = "Hello, World!";
    int len = strlen(input);

    printf("Original string: %s\n", input);

    compress(input, len);
    printf("Compressed string: %s\n", input);

    decompress(input, len);
    printf("Decompressed string: %s\n", input);

    return 0;
}

void compress(char *input, int len) {
    int i, j, k, l;
    char *p, *q, *r, *s;
    char magic[4];

    // Step 1: Find the longest substring that contains only one unique character
    //          and repeat it until the end of the string.
    for (i = 0; i < len; i++) {
        if (input[i] == 'a' || input[i] == 'e' || input[i] == 'i' || input[i] == 'o' || input[i] == 'u') {
            for (j = i + 1; j < len; j++) {
                if (input[j] == 'a' || input[j] == 'e' || input[j] == 'i' || input[j] == 'o' || input[j] == 'u') {
                    // Found a repeat!
                    for (k = i; k < j; k++) {
                        input[k] = '*';
                    }
                    i = j;
                    break;
                }
            }
        }
    }

    // Step 2: Find the longest substring that contains only two unique characters
    //          and repeat it until the end of the string.
    for (i = 0; i < len; i++) {
        if (input[i] == 'a' || input[i] == 'e' || input[i] == 'i' || input[i] == 'o' || input[i] == 'u') {
            for (j = i + 1; j < len; j++) {
                if (input[j] == 'b' || input[j] == 'c' || input[j] == 'd' || input[j] == 'f' || input[j] == 'g') {
                    // Found a repeat!
                    for (k = i; k < j; k++) {
                        input[k] = '*';
                    }
                    i = j;
                    break;
                }
            }
        }
    }

    // Step 3: Add a magic number to the compressed string
    strcpy(magic, "BADF00D");
    strcat(input, magic);

    // Step 4: Print the compressed string
    printf("Compressed string: %s\n", input);
}

void decompress(char *input, int len) {
    int i, j, k, l;
    char *p, *q, *r, *s;
    char magic[4];

    // Step 1: Remove the magic number from the compressed string
    strcpy(magic, input);
    strcpy(input, magic + 4);

    // Step 2: Find the longest substring that contains only one unique character
    //          and repeat it until the end of the string.
    for (i = 0; i < len; i++) {
        if (input[i] == 'a' || input[i] == 'e' || input[i] == 'i' || input[i] == 'o' || input[i] == 'u') {
            for (j = i + 1; j < len; j++) {
                if (input[j] == 'a' || input[j] == 'e' || input[j] == 'i' || input[j] == 'o' || input[j] == 'u') {
                    // Found a repeat!
                    for (k = i; k < j; k++) {
                        input[k] = '*';
                    }
                    i = j;
                    break;
                }
            }
        }
    }

    // Step 3: Find the longest substring that contains only two unique characters
    //          and repeat it until the end of the string.
    for (i = 0; i < len; i++) {
        if (input[i] == 'a' || input[i] == 'e' || input[i] == 'i' || input[i] == 'o' || input[i] == 'u') {
            for (j = i + 1; j < len; j++) {
                if (input[j] == 'b' || input[j] == 'c' || input[j] == 'd' || input[j] == 'f' || input[j] == 'g') {
                    // Found a repeat!
                    for (k = i; k < j; k++) {
                        input[k] = '*';
                    }
                    i = j;
                    break;
                }
            }
        }
    }

    // Step 4: Print the decompressed string
    printf("Decompressed string: %s\n", input);
}