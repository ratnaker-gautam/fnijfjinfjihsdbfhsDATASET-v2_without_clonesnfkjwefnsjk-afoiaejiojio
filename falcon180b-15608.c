//Falcon-180B DATASET v1.0 Category: Compression algorithms ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CODE_LENGTH 12
#define MAX_CODE_TABLE_SIZE 4096

typedef struct {
    char code;
    int frequency;
} CodeTableEntry;

void buildCodeTable(char *input, int inputSize, CodeTableEntry *codeTable) {
    int i, j;
    for (i = 0; i < 256; i++) {
        codeTable[i].frequency = 0;
    }
    for (i = 0; i < inputSize; i++) {
        codeTable[(int)input[i]].frequency++;
    }
    for (i = 0; i < 256; i++) {
        if (codeTable[i].frequency > 0) {
            codeTable[i].code = (char)(i + 'A');
            for (j = i + 1; j < 256; j++) {
                if (codeTable[j].frequency > 0 && codeTable[j].frequency <= codeTable[i].frequency) {
                    codeTable[j].code = (char)(j + 'A');
                }
            }
        }
    }
}

void encode(char *input, int inputSize, CodeTableEntry *codeTable, char *output) {
    int i;
    for (i = 0; i < inputSize; i++) {
        int codeIndex = (int)input[i] - 'A';
        if (codeIndex >= 0 && codeIndex < 256) {
            strncat(output, codeTable[codeIndex].code, 1);
        }
    }
}

void decode(char *input, int inputSize, CodeTableEntry *codeTable, char *output) {
    int i;
    for (i = 0; i < inputSize; i++) {
        int codeIndex = (int)input[i] - 'A';
        if (codeIndex >= 0 && codeIndex < 256) {
            strncat(output, (char)codeIndex + 'A', 1);
        }
    }
}

int main(int argc, char **argv) {
    FILE *inputFile, *outputFile;
    char inputBuffer[4096];
    char outputBuffer[4096];
    int inputSize, outputSize;

    if (argc!= 4) {
        printf("Usage: %s input_file output_file\n", argv[0]);
        return 1;
    }

    inputFile = fopen(argv[1], "rb");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    outputFile = fopen(argv[2], "wb");
    if (outputFile == NULL) {
        printf("Error opening output file.\n");
        fclose(inputFile);
        return 1;
    }

    CodeTableEntry codeTable[MAX_CODE_TABLE_SIZE];
    buildCodeTable((char *)"0123456789ABCDEF", 16, codeTable);

    while ((inputSize = fread(inputBuffer, 1, sizeof(inputBuffer), inputFile)) > 0) {
        encode(inputBuffer, inputSize, codeTable, outputBuffer);
        outputSize = strlen(outputBuffer);
        fwrite(outputBuffer, 1, outputSize, outputFile);
    }

    fclose(inputFile);
    fclose(outputFile);

    return 0;
}