//Falcon2-11B DATASET v1.0 Category: Compression algorithms ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void compress(char* input, int length, char* output) {
    int i, j, k;
    char buffer[1000];
    int numChars[256];

    for (i = 0; i < 256; i++) {
        numChars[i] = 0;
    }

    for (i = 0; i < length; i++) {
        numChars[input[i]]++;
    }

    for (i = 0; i < length; i++) {
        numChars[input[i]]--;
    }

    for (i = 0; i < length; i++) {
        for (j = 0; j < 256; j++) {
            if (numChars[j]!= 0) {
                numChars[j]--;
            }
        }
    }

    k = 0;
    for (i = 0; i < 256; i++) {
        if (numChars[i]!= 0) {
            while (numChars[i]!= 0) {
                buffer[k] = i;
                numChars[i]--;
                k++;
            }
        }
    }

    for (i = 0; i < length; i++) {
        output[i] = buffer[i];
    }
}

int main() {
    char input[] = "Hello, world!";
    int length = strlen(input);
    char output[length + 1];

    compress(input, length, output);

    printf("Original: %s\n", input);
    printf("Compressed: %s\n", output);

    return 0;
}