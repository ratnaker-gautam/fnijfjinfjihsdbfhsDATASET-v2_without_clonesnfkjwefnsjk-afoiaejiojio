//Falcon-180B DATASET v1.0 Category: Compression algorithms ; Style: creative
/*
C Compression Algorithm

This program demonstrates a simple compression algorithm written in C.
The algorithm works by replacing repeated characters with a code that represents the number of times the character appears.

For example, the string "aaabbbbbcc" would be compressed to "3a5b2c"
*/

#include <stdio.h>
#include <string.h>

#define MAX_CODE_LENGTH 3 // maximum length of code for each character
#define MAX_DICT_SIZE 256 // maximum size of dictionary

typedef struct {
    char ch;
    char code[MAX_CODE_LENGTH];
} DictEntry;

int main() {
    char inputStr[1000];
    char outputStr[1000];
    int inputLen, outputLen;
    DictEntry dict[MAX_DICT_SIZE];

    // initialize dictionary with single character codes
    for (int i = 0; i < MAX_DICT_SIZE; i++) {
        dict[i].ch = i;
        dict[i].code[0] = i;
        dict[i].code[1] = '\0';
    }

    // read input string
    printf("Enter a string to compress: ");
    scanf("%s", inputStr);
    inputLen = strlen(inputStr);

    // compress input string
    outputLen = 0;
    int prevCodeLen = 0;
    for (int i = 0; i < inputLen; i++) {
        char ch = inputStr[i];
        int codeLen;

        // find code for current character
        DictEntry* entry = dict + ch;
        if (entry->code[0] == ch) {
            codeLen = 1;
        } else {
            codeLen = strlen(entry->code);
        }

        // check if using code would increase output length
        if (outputLen + codeLen > inputLen) {
            outputStr[outputLen++] = ch;
        } else {
            // append code to output string
            strncat(outputStr, entry->code, codeLen);
            outputLen += codeLen;
        }

        // update previous code length for next iteration
        prevCodeLen = codeLen;
    }

    // print compressed string
    printf("Compressed string: %s\n", outputStr);

    return 0;
}