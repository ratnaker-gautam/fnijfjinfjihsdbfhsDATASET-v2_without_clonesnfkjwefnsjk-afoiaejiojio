//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Compressa's secret toolkit
char* encode(char* msg);
char* decode(char* encodedMsg);

int main() {
    // Our message, a secret formula that would make even ninjas jealous
    char message[] = "Mission: Sneak through enemy lines, seize secret documents. Codephrase: 'ShadowStrike'.";

    // Compressa, the master of compression, enters the scene
    char* encodedMsg = encode(message);
    printf("Encoded message (beware: it's a cryptic ninja puzzle!): %s\n", encodedMsg);

    // Time for Compressa to unleash her decoding prowess
    char* decodedMsg = decode(encodedMsg);
    printf("Decoded message (shhh, it's top secret!): %s\n", decodedMsg);

    // Mission accomplished! Compressa fades into the shadows, leaving behind a compressed masterpiece.
    return 0;
}

// Compressa's legendary encoding algorithm
char* encode(char* msg) {
    int len = strlen(msg);
    char* encodedMsg = malloc(len + 1);

    int i, count = 1;
    for (i = 1; i < len; i++) {
        if (msg[i] == msg[i - 1]) {
            count++;
        } else {
            encodedMsg[i - count] = msg[i - 1];
            encodedMsg[i - count + 1] = count + '0';
            count = 1;
        }
    }
    encodedMsg[i - count] = msg[i - 1];
    encodedMsg[i - count + 1] = count + '0';
    encodedMsg[i + 1] = '\0';

    return encodedMsg;
}

// Compressa's decoding wizardry
char* decode(char* encodedMsg) {
    int len = strlen(encodedMsg);
    char* decodedMsg = malloc(len + 1);

    int i, j, count;
    for (i = 0, j = 0; i < len; i++) {
        count = encodedMsg[i + 1] - '0';
        while (count--) {
            decodedMsg[j++] = encodedMsg[i];
        }
        i++;
    }
    decodedMsg[j] = '\0';

    return decodedMsg;
}