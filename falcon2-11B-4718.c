//Falcon2-11B DATASET v1.0 Category: Image Steganography ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX 1024

void encode(char *filename, char *message, int messageSize, int maxSize);
void decode(char *filename, int maxSize);

int main() {
    char filename[100];
    char message[MAX];
    int messageSize, maxSize;

    printf("Enter image filename: ");
    scanf("%s", filename);

    printf("Enter secret message: ");
    scanf("%s", message);

    printf("Enter secret message size: ");
    scanf("%d", &messageSize);

    printf("Enter maximum secret message size: ");
    scanf("%d", &maxSize);

    if (messageSize > maxSize) {
        printf("Secret message size exceeds maximum size.\n");
        return 0;
    }

    if (messageSize == 0) {
        printf("Secret message size cannot be zero.\n");
        return 0;
    }

    if (message[0] == '\0') {
        printf("Secret message cannot be empty.\n");
        return 0;
    }

    if (strcmp(filename, "output.bmp")!= 0) {
        encode(filename, message, messageSize, maxSize);
    } else {
        decode(filename, maxSize);
    }

    printf("Encoded/Decoded message:\n");
    printf("%s\n", message);

    free(message);
    return 0;
}

void encode(char *filename, char *message, int messageSize, int maxSize) {
    FILE *input, *output;
    unsigned char buffer[maxSize + 1];
    int readSize, i, j;

    input = fopen(filename, "rb");
    output = fopen("output.bmp", "wb");

    if (input == NULL || output == NULL) {
        printf("Error opening files.\n");
        return;
    }

    for (i = 0; i < maxSize; i++) {
        readSize = fread(buffer, 1, sizeof(buffer), input);
        if (readSize <= 0) {
            break;
        }

        for (j = 0; j < readSize; j++) {
            if (buffer[j]!= 0xFF) {
                buffer[j] = (buffer[j] & 0xF0) | (message[i % messageSize] & 0x0F);
            }
        }

        fwrite(buffer, sizeof(buffer), 1, output);
    }

    fclose(input);
    fclose(output);
}

void decode(char *filename, int maxSize) {
    FILE *input, *output;
    unsigned char buffer[maxSize + 1];
    int readSize, i, j;

    input = fopen(filename, "rb");
    output = fopen("output.txt", "w");

    if (input == NULL || output == NULL) {
        printf("Error opening files.\n");
        return;
    }

    for (i = 0; i < maxSize; i++) {
        readSize = fread(buffer, 1, sizeof(buffer), input);
        if (readSize <= 0) {
            break;
        }

        for (j = 0; j < readSize; j++) {
            if (buffer[j]!= 0xFF) {
                buffer[j] = (buffer[j] & 0x0F) | (0xF0 << 4);
            }
        }

        fprintf(output, "%c", buffer[0]);
    }

    fclose(input);
    fclose(output);
}