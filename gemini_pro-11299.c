//GEMINI-pro DATASET v1.0 Category: Image Steganography ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef union {
    struct {
        unsigned char b1 : 1;
        unsigned char b2 : 1;
        unsigned char b3 : 1;
        unsigned char b4 : 1;
        unsigned char b5 : 1;
        unsigned char b6 : 1;
        unsigned char b7 : 1;
        unsigned char b8 : 1;
    };
    unsigned char byte;
} Byte;

unsigned char *get_bit_array(char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("Error opening file");
        exit(1);
    }

    fseek(fp, 0L, SEEK_END);
    long fileSize = ftell(fp);
    rewind(fp);

    unsigned char *data = malloc(fileSize);
    if (data == NULL) {
        perror("Error allocating memory");
        exit(1);
    }

    fread(data, 1, fileSize, fp);
    fclose(fp);

    unsigned char *bitArray = malloc(fileSize * 8);
    if (bitArray == NULL) {
        perror("Error allocating memory");
        exit(1);
    }

    for (long i = 0; i < fileSize; i++) {
        Byte byte = {data[i]};
        bitArray[i * 8] = byte.b1;
        bitArray[i * 8 + 1] = byte.b2;
        bitArray[i * 8 + 2] = byte.b3;
        bitArray[i * 8 + 3] = byte.b4;
        bitArray[i * 8 + 4] = byte.b5;
        bitArray[i * 8 + 5] = byte.b6;
        bitArray[i * 8 + 6] = byte.b7;
        bitArray[i * 8 + 7] = byte.b8;
    }

    return bitArray;
}

void write_message(char *filename, char *message) {
    unsigned char *bitArray = get_bit_array(filename);
    long bitArraySize = strlen(bitArray);

    long messageSize = strlen(message);
    if (messageSize > bitArraySize) {
        printf("Message is too long to fit in the image.\n");
        return;
    }

    for (long i = 0; i < messageSize; i++) {
        Byte byte = {bitArray[i * 8]};
        byte.b1 = (message[i] >> 7) & 1;
        byte.b2 = (message[i] >> 6) & 1;
        byte.b3 = (message[i] >> 5) & 1;
        byte.b4 = (message[i] >> 4) & 1;
        byte.b5 = (message[i] >> 3) & 1;
        byte.b6 = (message[i] >> 2) & 1;
        byte.b7 = (message[i] >> 1) & 1;
        byte.b8 = message[i] & 1;

        bitArray[i * 8] = byte.byte;
    }

    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        perror("Error opening file");
        exit(1);
    }

    fwrite(bitArray, 1, bitArraySize, fp);
    fclose(fp);

    printf("Message written to image.\n");
}

void read_message(char *filename) {
    unsigned char *bitArray = get_bit_array(filename);
    long bitArraySize = strlen(bitArray);

    char message[bitArraySize / 8 + 1];
    memset(message, 0, sizeof(message));

    for (long i = 0; i < bitArraySize; i += 8) {
        Byte byte = {bitArray[i]};
        message[i / 8] |= byte.b1 << 7;
        message[i / 8] |= byte.b2 << 6;
        message[i / 8] |= byte.b3 << 5;
        message[i / 8] |= byte.b4 << 4;
        message[i / 8] |= byte.b5 << 3;
        message[i / 8] |= byte.b6 << 2;
        message[i / 8] |= byte.b7 << 1;
        message[i / 8] |= byte.b8;
    }

    printf("Message: %s\n", message);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        printf("Usage: %s <image.bmp> <write/read> <message>\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];
    char *option = argv[2];
    char *message = argv[3];

    if (strcmp(option, "write") == 0) {
        write_message(filename, message);
    } else if (strcmp(option, "read") == 0) {
        read_message(filename);
    } else {
        printf("Invalid option. Please use \"write\" or \"read\".\n");
        return 1;
    }

    return 0;
}