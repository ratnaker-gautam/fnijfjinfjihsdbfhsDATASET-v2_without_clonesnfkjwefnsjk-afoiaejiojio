//Falcon-180B DATASET v1.0 Category: Compression algorithms ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CODE 256
#define MAX_LENGTH 4096

typedef struct {
    int length;
    int code;
} CodeTable;

void initTable(CodeTable table[256]) {
    int i;
    for (i = 0; i < 256; i++) {
        table[i].length = 0;
        table[i].code = 0;
    }
}

void encode(char *input, int inputLength, CodeTable table[256]) {
    int i, j;
    char *output = (char *)malloc(MAX_LENGTH);
    int outputLength = 0;

    for (i = 0; i < inputLength; i++) {
        j = 0;
        while (j < MAX_CODE && table[input[i]].length > 0 && table[input[i]].length == j) {
            output[outputLength++] = table[input[i]].code;
            i += table[input[i]].length - 1;
        }

        if (j == MAX_CODE) {
            table[input[i]].code = 0;
            table[input[i]].length = 0;
        } else {
            table[input[i]].code = j++;
            table[input[i]].length = 1;
        }
    }

    output[outputLength] = '\0';
    printf("Compressed string: %s\n", output);
    free(output);
}

void decode(char *input, int inputLength, CodeTable table[256]) {
    int i, j;
    char *output = (char *)malloc(MAX_LENGTH);
    int outputLength = 0;

    for (i = 0; i < inputLength; i++) {
        j = 0;
        while (j < MAX_CODE && table[input[i]].length > 0 && table[input[i]].length == j) {
            output[outputLength++] = input[i];
            i += table[input[i]].length - 1;
        }

        if (j == MAX_CODE) {
            output[outputLength++] = input[i];
        }
    }

    output[outputLength] = '\0';
    printf("Decompressed string: %s\n", output);
    free(output);
}

int main() {
    char input[MAX_LENGTH];
    CodeTable table[256];

    initTable(table);

    printf("Enter a string to compress: ");
    scanf("%s", input);

    encode(input, strlen(input), table);

    printf("Enter the compressed string to decompress: ");
    scanf("%s", input);

    decode(input, strlen(input), table);

    return 0;
}