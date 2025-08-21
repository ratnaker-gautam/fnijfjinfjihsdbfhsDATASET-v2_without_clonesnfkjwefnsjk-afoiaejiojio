//Falcon-180B DATASET v1.0 Category: Compression algorithms ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CODE_LENGTH 12
#define MAX_CODE_TABLE_SIZE 4096

typedef struct {
    char *code;
    int length;
} CodeTableEntry;

void initCodeTable(CodeTableEntry *table) {
    memset(table, 0, sizeof(CodeTableEntry) * MAX_CODE_TABLE_SIZE);
}

int getCode(CodeTableEntry *table, char *str) {
    int len = strlen(str);
    if (len > MAX_CODE_LENGTH) {
        len = MAX_CODE_LENGTH;
    }
    return table[(int)str[0]].length + 1;
}

void addEntry(CodeTableEntry *table, char *str) {
    int len = strlen(str);
    if (len > MAX_CODE_LENGTH) {
        len = MAX_CODE_LENGTH;
    }
    table[(int)str[0]].code = str;
    table[(int)str[0]].length = len;
}

int main() {
    FILE *inFile, *outFile;
    char inputBuffer[4096];
    char outputBuffer[4096];
    int inputIndex = 0, outputIndex = 0;
    int codeTableSize = 0;
    CodeTableEntry codeTable[MAX_CODE_TABLE_SIZE];

    initCodeTable(codeTable);

    inFile = fopen("input.txt", "r");
    if (inFile == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    outFile = fopen("output.txt", "w");
    if (outFile == NULL) {
        printf("Error: Could not open output file.\n");
        return 1;
    }

    while (fgets(inputBuffer, sizeof(inputBuffer), inFile)!= NULL) {
        char *ptr = inputBuffer;
        while (*ptr!= '\0') {
            if (codeTable[*ptr].length == 0) {
                addEntry(codeTable, ptr);
            }
            outputBuffer[outputIndex++] = (char)(codeTable[*ptr].length & 0xff);
            outputBuffer[outputIndex++] = (char)((codeTable[*ptr].length >> 8) & 0xff);
            outputBuffer[outputIndex++] = *ptr;
            ptr++;
        }
        inputIndex += strlen(inputBuffer);
    }

    fclose(inFile);
    fclose(outFile);

    return 0;
}