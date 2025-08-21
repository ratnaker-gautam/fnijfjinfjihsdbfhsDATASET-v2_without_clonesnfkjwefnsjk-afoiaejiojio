//Falcon-180B DATASET v1.0 Category: Compression algorithms ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CODE_LENGTH 12
#define MAX_CODE_TABLE_SIZE 4096

typedef struct {
    char code[MAX_CODE_LENGTH];
    int length;
} LZ77Code;

typedef struct {
    LZ77Code codeTable[MAX_CODE_TABLE_SIZE];
    int tableSize;
    int currentCode;
} LZ77Compressor;

void InitializeCompressor(LZ77Compressor* compressor) {
    compressor->tableSize = 0;
    compressor->currentCode = 0;
}

void AddCode(LZ77Compressor* compressor, char* input, int inputSize) {
    int i;
    for (i = 0; i < inputSize; i++) {
        if (compressor->tableSize >= MAX_CODE_TABLE_SIZE) {
            return;
        }
        if (i == 0 || strcmp(input + i, input + i - 1)!= 0) {
            compressor->codeTable[compressor->tableSize].code[compressor->codeTable[compressor->tableSize].length++] = input[i];
            compressor->tableSize++;
        }
    }
}

void Compress(LZ77Compressor* compressor, char* input, int inputSize, char* output) {
    int i, j;
    for (i = 0, j = 0; i < inputSize; i++) {
        if (compressor->tableSize >= MAX_CODE_TABLE_SIZE) {
            break;
        }
        if (i == 0 || strcmp(input + i, input + i - 1)!= 0) {
            LZ77Code* code = &compressor->codeTable[compressor->tableSize - 1];
            if (code->length > 1 && strcmp(input + i - code->length, code->code) == 0) {
                output[j++] = (char) (0x80 | (i - code->length - 1));
            } else {
                output[j++] = input[i];
            }
        } else {
            output[j++] = 0;
        }
    }
}

int main() {
    char input[] = "The quick brown fox jumps over the lazy dog. ";
    char output[4096];
    LZ77Compressor compressor;
    InitializeCompressor(&compressor);
    AddCode(&compressor, input, strlen(input));
    Compress(&compressor, input, strlen(input), output);
    printf("%s\n", output);
    return 0;
}