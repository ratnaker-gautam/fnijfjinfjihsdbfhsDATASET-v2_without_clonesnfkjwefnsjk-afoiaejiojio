//Falcon-180B DATASET v1.0 Category: QR code reader ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CODE_WORDS 100
#define MAX_CODE_WORD_LENGTH 8

typedef struct {
    int length;
    char data[MAX_CODE_WORD_LENGTH];
} QRCodeWord;

int main() {
    char input[MAX_CODE_WORDS];
    int numWords = 0;
    int i, j;
    int mode = 0;
    QRCodeWord words[MAX_CODE_WORDS];

    printf("Enter QR code data: ");
    fgets(input, sizeof(input), stdin);

    for (i = 0; input[i]; i++) {
        if (isspace(input[i])) {
            continue;
        }

        if (numWords >= MAX_CODE_WORDS) {
            break;
        }

        if (mode == 0) {
            for (j = 0; j < i; j++) {
                if (!isdigit(input[j])) {
                    mode = 1;
                    break;
                }
            }

            if (mode == 0) {
                words[numWords].length = atoi(input + j);
                strncpy(words[numWords].data, input + i + 1, MAX_CODE_WORD_LENGTH);
                numWords++;
            }
        } else {
            for (j = 0; j < i; j++) {
                if (!isxdigit(input[j])) {
                    break;
                }
            }

            strncpy(words[numWords].data, input + i, j);
            words[numWords].length = j;
            numWords++;
        }
    }

    for (i = 0; i < numWords; i++) {
        printf("Word %d: ", i);
        for (j = 0; j < words[i].length; j++) {
            printf("%02X ", (unsigned char)words[i].data[j]);
        }
        printf("\n");
    }

    return 0;
}