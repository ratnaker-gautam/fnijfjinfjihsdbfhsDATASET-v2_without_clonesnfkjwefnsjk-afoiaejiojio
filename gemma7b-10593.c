//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: Romeo and Juliet
// Capulet and Montague compress their secret messages using a unique algorithm

#include <stdio.h>
#include <stdlib.h>

#define MAX 100

void compress(char **msg, int **len) {

    int i, j, count = 0, uniqueChar = 0, originalLen = *len;
    char uniqueChars[MAX];

    for (i = 0; i < originalLen; i++) {
        char currentChar = msg[i];
        int found = 0;
        for (j = 0; j < uniqueChar; j++) {
            if (currentChar == uniqueChars[j]) {
                found = 1;
            }
        }
        if (!found) {
            uniqueChars[uniqueChar] = currentChar;
            count++;
        }
    }

    *len = count;
    msg = realloc(msg, sizeof(char *) * (originalLen + 1));
    msg[originalLen] = NULL;

    i = 0;
    for (j = 0; j < originalLen; j++) {
        char currentChar = msg[j];
        int occurrences = 0;
        for (i = 0; i < count; i++) {
            if (currentChar == uniqueChars[i]) {
                occurrences++;
            }
        }
        msg[j] = occurrences;
    }
}

int main() {

    char *capuletMessage = "Montague is a liar, but Capulet is a good father.";
    int capuletMessageLen = strlen(capuletMessage);

    char *montageMessage = "Capulet is a bully, but Montague is a good son.";
    int montageMessageLen = strlen(montageMessage);

    int compressCapuletMessageLen, compressMontagueMessageLen;

    compress(&capuletMessage, &compressCapuletMessageLen);
    compress(&montageMessage, &compressMontagueMessageLen);

    printf("Capulet's message length: %d\n", compressCapuletMessageLen);
    printf("Montague's message length: %d\n", compressMontagueMessageLen);

    return 0;
}