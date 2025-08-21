//Falcon2-11B DATASET v1.0 Category: Compression algorithms ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to compress a string
char* compressString(char* str) {
    int count = 0;
    char* compressedStr = (char*)malloc(sizeof(char) * (strlen(str) * 2 + 1));

    for (int i = 0; i < strlen(str); i++) {
        if (str[i] == str[i+1]) {
            count++;
            strcpy(compressedStr + strlen(compressedStr) - count, str + i);
            strcpy(compressedStr + strlen(compressedStr) - count + strlen(str + i), "");
            i += count;
        } else {
            strcpy(compressedStr + strlen(compressedStr) - count, str + i);
            strcpy(compressedStr + strlen(compressedStr) - count + strlen(str + i), "");
            count = 0;
        }
    }

    if (strlen(compressedStr) > strlen(str)) {
        free(compressedStr);
        return str;
    }

    return compressedStr;
}

// Function to decompress a string
char* decompressString(char* str) {
    int count = 0;
    char* decompressedStr = (char*)malloc(sizeof(char) * (strlen(str) + 1));

    for (int i = 0; i < strlen(str); i++) {
        if (str[i] == '\0') {
            break;
        }

        if (str[i] == '\'') {
            strcpy(decompressedStr + strlen(decompressedStr) - count, str + i);
            count = 0;
        } else {
            strcpy(decompressedStr + strlen(decompressedStr) - count, str + i);
            count++;
        }
    }

    return decompressedStr;
}

int main() {
    char str[] = "aabcccccaaa";
    char compressedStr = 'a';
    char decompressedStr = 'd';
    char decompressedStr2 = 'e';

    printf("Original String: %s\n", str);
    printf("Compressed String: %c\n", compressedStr);
    printf("Decompressed String: %c\n", decompressedStr);
    printf("Decompressed String 2: %c\n", decompressedStr2);

    printf("\n");

    char* compressedStr2 = compressString(str);
    char* decompressedStr3 = decompressString(compressedStr2);

    printf("Compressed String 2: %s\n", compressedStr2);
    printf("Decompressed String 3: %s\n", decompressedStr3);

    free(compressedStr2);
    free(decompressedStr3);

    return 0;
}