//Falcon-180B DATASET v1.0 Category: Huffman Coding Implementation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

#define MAX_CHARS 256
#define MAX_CODES 4096

typedef struct {
    char ch;
    int freq;
    int code;
} Node;

void initCodeTable(int *codeTable) {
    for (int i = 0; i < MAX_CODES; i++) {
        codeTable[i] = 0;
    }
}

void buildCodeTable(char text[], int textLen, Node *nodeTable, int *codeTable) {
    int nodeCount = 0;
    for (int i = 0; i < textLen; i++) {
        char ch = tolower(text[i]);
        Node *currNode = &nodeTable[nodeCount++];
        currNode->ch = ch;
        currNode->freq = 1;
        currNode->code = 0;
    }

    int code = 0;
    for (int i = 0; i < nodeCount; i++) {
        Node *currNode = &nodeTable[i];
        currNode->code = code;
        code += currNode->freq;
    }

    for (int i = 0; i < nodeCount; i++) {
        Node *currNode = &nodeTable[i];
        codeTable[currNode->ch] = currNode->code;
    }
}

void encode(char inputText[], int inputTextLen, char outputText[], int *outputTextLen) {
    Node nodeTable[MAX_CHARS];
    int codeTable[MAX_CODES];
    initCodeTable(codeTable);
    buildCodeTable(inputText, inputTextLen, nodeTable, codeTable);

    int outputTextSize = 0;
    for (int i = 0; i < inputTextLen; i++) {
        char ch = tolower(inputText[i]);
        Node *currNode = &nodeTable[ch];
        outputText[outputTextSize++] = currNode->code;
    }

    *outputTextLen = outputTextSize;
}

void decode(char inputText[], int inputTextLen, char outputText[], int *outputTextLen) {
    Node nodeTable[MAX_CHARS];
    int codeTable[MAX_CODES];
    initCodeTable(codeTable);
    buildCodeTable(inputText, inputTextLen, nodeTable, codeTable);

    int outputTextSize = 0;
    for (int i = 0; i < inputTextLen; i++) {
        int code = inputText[i];
        if (code == 0) {
            break;
        }

        Node *currNode = &nodeTable[code];
        outputText[outputTextSize++] = currNode->ch;
    }

    *outputTextLen = outputTextSize;
}

int main() {
    char inputText[] = "This is an example of Huffman coding!";
    int inputTextLen = strlen(inputText);

    char outputText[MAX_CHARS];
    int outputTextLen;

    encode(inputText, inputTextLen, outputText, &outputTextLen);
    printf("Encoded text: %.*s\n", outputTextLen, outputText);

    char decodedText[MAX_CHARS];
    int decodedTextLen;

    decode(outputText, outputTextLen, decodedText, &decodedTextLen);
    printf("Decoded text: %.*s\n", decodedTextLen, decodedText);

    return 0;
}