//Falcon-180B DATASET v1.0 Category: Compression algorithms ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHARS_IN_CODE 256
#define MAX_CODE_SIZE 12

typedef struct {
    char ch;
    int freq;
    int code;
} CodeTable;

void buildCodeTable(char *text, int len, CodeTable *table) {
    int i, j, maxFreq = 0;
    for (i = 0; i < MAX_CHARS_IN_CODE; i++) {
        table[i].ch = '\0';
        table[i].freq = 0;
        table[i].code = 0;
    }
    for (i = 0; i < len; i++) {
        table[text[i]].freq++;
    }
    for (i = 0; i < MAX_CHARS_IN_CODE; i++) {
        if (table[i].freq > maxFreq) {
            maxFreq = table[i].freq;
        }
    }
    for (i = 0; i < MAX_CHARS_IN_CODE; i++) {
        if (table[i].freq!= 0) {
            table[i].code = (int) (log((double) maxFreq / table[i].freq) / log(2.0));
            j = 0;
            while (table[j].code > table[i].code) {
                table[j].code--;
                j++;
            }
        }
    }
}

void encode(char *text, int len, CodeTable *table, FILE *outFile) {
    int i;
    for (i = 0; i < len; i++) {
        fprintf(outFile, "%c", table[text[i]].code);
    }
}

void decode(char *text, int len, CodeTable *table, FILE *outFile) {
    int i;
    for (i = 0; i < len; i++) {
        fprintf(outFile, "%c", table[text[i]].ch);
    }
}

int main() {
    FILE *inFile, *outFile;
    char inputText[100000], outputText[100000];
    int inputLen, outputLen;
    CodeTable table[MAX_CHARS_IN_CODE];

    inFile = fopen("input.txt", "r");
    if (inFile == NULL) {
        printf("Error: Could not open input file!\n");
        return 1;
    }
    fseek(inFile, 0, SEEK_END);
    inputLen = ftell(inFile);
    fseek(inFile, 0, SEEK_SET);
    fread(inputText, 1, inputLen, inFile);
    fclose(inFile);

    buildCodeTable(inputText, inputLen, table);

    outFile = fopen("output.txt", "w");
    if (outFile == NULL) {
        printf("Error: Could not open output file!\n");
        return 1;
    }
    encode(inputText, inputLen, table, outFile);
    fclose(outFile);

    inFile = fopen("output.txt", "r");
    if (inFile == NULL) {
        printf("Error: Could not open output file!\n");
        return 1;
    }
    fseek(inFile, 0, SEEK_END);
    outputLen = ftell(inFile);
    fseek(inFile, 0, SEEK_SET);
    fread(outputText, 1, outputLen, inFile);
    fclose(inFile);

    outFile = fopen("decompressed.txt", "w");
    if (outFile == NULL) {
        printf("Error: Could not open output file!\n");
        return 1;
    }
    decode(outputText, outputLen, table, outFile);
    fclose(outFile);

    return 0;
}