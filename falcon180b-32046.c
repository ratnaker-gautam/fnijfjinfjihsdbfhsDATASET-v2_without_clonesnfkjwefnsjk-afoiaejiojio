//Falcon-180B DATASET v1.0 Category: Compression algorithms ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CODE_LEN 4096
#define MAX_CODE_TABLE_LEN 4096

typedef struct {
    int code;
    int len;
} CodeTable;

void initCodeTable(CodeTable *codeTable) {
    memset(codeTable, 0, sizeof(CodeTable) * MAX_CODE_TABLE_LEN);
}

void buildCodeTable(char *input, CodeTable *codeTable) {
    int len = strlen(input);
    int i = 0;
    while (i < len) {
        int j = i;
        while (j < len && input[j] == input[i]) {
            j++;
        }
        if (j - i > 1) {
            codeTable[input[i]].code = i;
            codeTable[input[i]].len = j - i;
            i = j;
        } else {
            i++;
        }
    }
}

void compress(char *input, char *output, CodeTable *codeTable) {
    int inLen = strlen(input);
    int outLen = 0;
    int i = 0;
    while (i < inLen) {
        int j = i;
        while (j < inLen && input[j] == input[i]) {
            j++;
        }
        if (j - i > 1) {
            char code = input[i];
            output[outLen++] = code;
            i = j;
        } else {
            output[outLen++] = input[i++];
        }
    }
    output[outLen] = '\0';
}

void decompress(char *input, char *output, CodeTable *codeTable) {
    int inLen = strlen(input);
    int outLen = 0;
    int i = 0;
    while (i < inLen) {
        if (input[i] >= 'a' && input[i] <= 'z') {
            int len = codeTable[input[i]].len;
            int j = i + 1;
            while (j < inLen && input[j] == input[i]) {
                j++;
            }
            if (j - i == len) {
                memset(output + outLen, input[i], len);
                outLen += len;
                i = j;
            } else {
                fprintf(stderr, "Invalid compressed data\n");
                exit(1);
            }
        } else {
            output[outLen++] = input[i++];
        }
    }
    output[outLen] = '\0';
}

int main() {
    char input[MAX_CODE_LEN];
    char output[MAX_CODE_LEN];
    CodeTable codeTable[MAX_CODE_TABLE_LEN];

    initCodeTable(codeTable);

    printf("Enter input: ");
    fgets(input, MAX_CODE_LEN, stdin);

    buildCodeTable(input, codeTable);

    compress(input, output, codeTable);

    printf("Compressed data: %s\n", output);

    decompress(output, input, codeTable);

    printf("Decompressed data: %s\n", input);

    return 0;
}