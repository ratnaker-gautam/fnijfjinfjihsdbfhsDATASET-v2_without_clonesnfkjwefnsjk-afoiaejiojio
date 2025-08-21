//Falcon-180B DATASET v1.0 Category: Compression algorithms ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CODE_LENGTH 12
#define MAX_CODE_VALUE 4095
#define EOF_CODE 256
#define CLEAR_CODE 257
#define FIRST_CODE 258

typedef struct {
    char symbol;
    unsigned int code;
} Code;

Code table[MAX_CODE_VALUE + 1];

void initTable() {
    int i;
    for (i = 0; i <= MAX_CODE_VALUE; i++) {
        table[i].symbol = '\0';
        table[i].code = 0;
    }
}

void encode(char input[], int inputSize, char output[]) {
    int i, j;
    unsigned int code;
    char *ptr;

    initTable();

    for (i = 0; i < inputSize; i++) {
        code = (unsigned int)input[i];
        if (table[code].symbol == '\0') {
            table[code].symbol = input[i];
            table[code].code = (unsigned int)i + FIRST_CODE;
        }
    }

    ptr = output;
    *ptr++ = CLEAR_CODE;

    for (i = 0; i < inputSize; i++) {
        code = (unsigned int)input[i];
        if (table[code].symbol!= '\0') {
            *ptr++ = table[code].code;
        } else {
            *ptr++ = EOF_CODE;
        }
    }

    *ptr = '\0';
}

void decode(char input[], int inputSize, char output[]) {
    int i, j;
    unsigned int code;
    char *ptr;

    initTable();

    ptr = input;
    while (*ptr!= CLEAR_CODE) {
        code = *ptr++;
        if (code!= EOF_CODE) {
            output[j++] = table[code].symbol;
        }
    }

    output[j] = '\0';
}

int main() {
    char input[100] = "The quick brown fox jumps over the lazy dog. ";
    char output[200];

    encode(input, strlen(input), output);

    printf("Encoded string: %s\n", output);

    decode(output, strlen(output), input);

    printf("Decoded string: %s\n", input);

    return 0;
}