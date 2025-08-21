//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 1024
#define THRESHOLD 2
#define MAGIC_NUMBER 42

void surrealCompress(const char *input, char *output) {
    int count = 1;
    int outputIndex = 0;
    char lastChar = input[0]; // Start with the first character

    for (int i = 1; input[i] != '\0'; i++) {
        if (input[i] == lastChar) {
            count++;
        } else {
            if (count > THRESHOLD) {
                outputIndex += sprintf(&output[outputIndex], "%d%c", count, lastChar);
            } else {
                for (int j = 0; j < count; j++) {
                    output[outputIndex++] = lastChar;
                }
            }
            lastChar = input[i];
            count = 1;
        }
    }
    // Handle the last set of characters
    if (count > THRESHOLD) {
        outputIndex += sprintf(&output[outputIndex], "%d%c", count, lastChar);
    } else {
        for (int j = 0; j < count; j++) {
            output[outputIndex++] = lastChar;
        }
    }
    output[outputIndex] = '\0'; // Null-terminate the output string
}

int surrealDecrypt(const char *compressed, char *decompressed) {
    int outputIndex = 0;
    int i = 0;
    while (compressed[i] != '\0') {
        if (isdigit(compressed[i])) {
            int count = 0;
            while (isdigit(compressed[i])) {
                count = count * 10 + (compressed[i] - '0');
                i++;
            }
            char ch = compressed[i];
            for (int j = 0; j < count; j++) {
                decompressed[outputIndex++] = ch; // Repeat the character count times
            }
        } else {
            decompressed[outputIndex++] = compressed[i]; // Just copy the character
        }
        i++;
    }
    decompressed[outputIndex] = '\0'; // Null-terminate decompressed string
    return outputIndex;
}

void surrealEcho(const char *message) {
    printf("Echoing the surreal message: \n%s\n", message);
    for (int i = 0; message[i] != '\0'; i++) {
        putchar(message[i]);
        if (i % 5 == 4) {
            putchar(' '); // Separate every five characters with a space
        }
    }
    putchar('\n');
}

int main() {
    char input[MAX_LEN];
    char compressed[MAX_LEN];
    char decompressed[MAX_LEN];

    printf("Welcome to the surreal compression machine!\n");
    printf("You are about to enter the world of absurdity. Please type your message:\n");

    if (!fgets(input, sizeof(input), stdin)) {
        perror("Error reading input");
        return EXIT_FAILURE;
    }

    // Remove the newline character from the input
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    // Surreal compression of the input
    surrealCompress(input, compressed);
    surrealEcho(compressed); // Echo the compressed output

    // Surreal decompression of the input
    surrealDecrypt(compressed, decompressed);
    surrealEcho(decompressed); // Echo the decompressed output

    printf("Done dancing with characters, thank you for joining us in the absurd!\n");

    return EXIT_SUCCESS;
}