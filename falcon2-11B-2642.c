//Falcon2-11B DATASET v1.0 Category: Huffman Coding Implementation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to calculate the frequency of a character in a string
int calculateFrequency(char* str, int len) {
    int freq[256] = {0};
    int i;
    for (i = 0; i < len; i++) {
        freq[str[i]]++;
    }
    return freq;
}

// Function to build the Huffman tree
void buildHuffmanTree(int* freq, int len, int** freqArr) {
    int i, j, k;
    int min = 0;
    int minIndex = 0;
    for (i = 1; i < len; i++) {
        if (freq[i] < freq[min]) {
            min = i;
            minIndex = i;
        }
    }
    for (i = 0; i < len; i++) {
        if (freq[i] == freq[min]) {
            freqArr[i][0] = minIndex;
        }
    }
    k = len - 1;
    while (k > 0) {
        min = 0;
        minIndex = 0;
        for (i = 1; i < k; i++) {
            if (freq[k - i] < freq[min]) {
                min = k - i;
                minIndex = k - i;
            }
        }
        freqArr[k][0] = minIndex;
        k -= 1;
    }
}

// Function to print the Huffman tree
void printHuffmanTree(int* freq, int len, int** freqArr) {
    int i, j;
    int* freqCopy = (int*)malloc(len * sizeof(int));
    for (i = 0; i < len; i++) {
        freqCopy[i] = freq[i];
    }
    buildHuffmanTree(freqCopy, len, freqArr);
    for (i = 0; i < len; i++) {
        for (j = 0; j < len; j++) {
            printf("%d ", freqArr[i][j]);
        }
        printf("\n");
    }
}

// Function to create the Huffman codes for the characters in the input string
void createHuffmanCodes(char* str, int len, int** freqArr) {
    int i, j;
    int* freqCopy = (int*)malloc(len * sizeof(int));
    for (i = 0; i < len; i++) {
        freqCopy[i] = freqArr[i][0];
    }
    buildHuffmanTree(freqCopy, len, freqArr);
    printf("Huffman codes for the characters in the input string:\n");
    for (i = 0; i < len; i++) {
        printf("%c: ", str[i]);
        for (j = 0; j < len; j++) {
            if (freqArr[i][j] == i) {
                printf("%d", j + 1);
            } else {
                printf("0");
            }
        }
        printf("\n");
    }
}

int main() {
    char str[] = "abracadabra";
    int len = strlen(str);
    int* freq = calculateFrequency(str, len);
    int** freqArr = (int**)malloc(len * sizeof(int*));
    for (int i = 0; i < len; i++) {
        freqArr[i] = (int*)malloc(len * sizeof(int));
    }
    for (int i = 0; i < len; i++) {
        freqArr[i][0] = freq[i];
    }
    printHuffmanTree(freq, len, freqArr);
    createHuffmanCodes(str, len, freqArr);
    return 0;
}