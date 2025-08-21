//Falcon2-11B DATASET v1.0 Category: Huffman Coding Implementation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to calculate the frequency of characters in a string
int calculateFrequency(const char* str, int len) {
    int freq[256] = {0};
    int i;

    for (i = 0; i < len; i++) {
        freq[str[i]]++;
    }

    return freq[0];
}

// Function to generate Huffman codes for characters
void generateHuffmanCodes(int* freq, int len, int* codes, char* str) {
    int i, j;
    int maxFreq = 0;
    int currFreq = 0;

    for (i = 0; i < len; i++) {
        if (freq[i] > maxFreq) {
            maxFreq = freq[i];
            currFreq = i;
        }
    }

    // Build Huffman tree
    int* nodes = (int*)malloc(sizeof(int) * (maxFreq + 1));
    memset(nodes, 0, sizeof(int) * (maxFreq + 1));

    int treeSize = maxFreq;
    int* parent = (int*)malloc(sizeof(int) * treeSize);
    int* leftChild = (int*)malloc(sizeof(int) * treeSize);
    int* rightChild = (int*)malloc(sizeof(int) * treeSize);

    nodes[currFreq] = 1;
    parent[currFreq] = currFreq;
    leftChild[currFreq] = -1;
    rightChild[currFreq] = -1;

    int left = 2;
    int right = 2;

    for (i = 2; i < treeSize; i++) {
        if (freq[parent[i]] > freq[leftChild[i]]) {
            nodes[i] = left;
            parent[i] = parent[leftChild[i]];
            leftChild[parent[leftChild[i]]] = i;
        } else {
            nodes[i] = right;
            parent[i] = parent[rightChild[i]];
            rightChild[parent[rightChild[i]]] = i;
        }
        left++;
        right++;
    }

    // Assign Huffman codes to characters
    int* code = (int*)malloc(sizeof(int) * len);
    memset(code, 0, sizeof(int) * len);
    int codeIndex = 0;

    for (i = 0; i < len; i++) {
        if (freq[i] == maxFreq) {
            code[i] = 0;
            codes[str[i]] = 0;
        } else {
            int nodeIndex = i;

            while (nodeIndex!= -1) {
                if (codeIndex < len) {
                    codes[str[codeIndex]] = codes[str[codeIndex]] ^ codes[str[codeIndex] - 1];
                    code[codeIndex] = 1;
                    codeIndex++;
                }

                if (nodes[nodeIndex] == left) {
                    nodeIndex = leftChild[nodeIndex];
                } else {
                    nodeIndex = rightChild[nodeIndex];
                }
            }
        }
    }
}

// Function to compress a string using Huffman codes
void compressString(const char* str, int len, int* codes) {
    int i;
    int compressedStr[len];
    int compressedLen = 0;

    for (i = 0; i < len; i++) {
        compressedStr[compressedLen] = codes[str[i]];
        compressedLen++;
    }

    printf("Compressed string: ");
    for (i = 0; i < compressedLen; i++) {
        printf("%d ", compressedStr[i]);
    }
    printf("\n");
}

// Function to decompress a string using Huffman codes
void decompressString(const char* str, int len, int* codes) {
    int i;
    int decompressedStr[len];
    int decompressedLen = 0;

    for (i = 0; i < len; i++) {
        decompressedStr[decompressedLen] = codes[str[i]];
        decompressedLen++;
    }

    printf("Decompressed string: ");
    for (i = 0; i < decompressedLen; i++) {
        printf("%d ", decompressedStr[i]);
    }
    printf("\n");
}

int main() {
    const char* str = "aabcccccaaa";
    int len = strlen(str);
    int* freq = (int*)malloc(sizeof(int) * len);
    memset(freq, 0, sizeof(int) * len);
    int* codes = (int*)malloc(sizeof(int) * len);
    memset(codes, 0, sizeof(int) * len);

    int maxFreq = calculateFrequency(str, len);
    generateHuffmanCodes(freq, len, codes, str);

    compressString(str, len, codes);
    decompressString(str, len, codes);

    free(freq);
    free(codes);

    return 0;
}