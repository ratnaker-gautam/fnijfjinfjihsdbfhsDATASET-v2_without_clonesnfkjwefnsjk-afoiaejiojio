//MISTRAL-7B DATASET v1.0 Category: File Encyptor ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define KEY "FrolicsAndFluffers"

void encryptByte(unsigned char *byte) {
    for (int i = 0; i < strlen(KEY); i++) {
        *byte ^= KEY[i % strlen(KEY)];
    }
}

void encryptFile(char *inputFilePath, char *outputFilePath) {
    int inputFileFD = open(inputFilePath, O_RDONLY);
    if (inputFileFD < 0) {
        perror("Error opening input file");
        exit(EXIT_FAILURE);
    }

    int outputFileFD = open(outputFilePath, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (outputFileFD < 0) {
        perror("Error opening output file");
        close(inputFileFD);
        exit(EXIT_FAILURE);
    }

    char inputByte;
    unsigned char encryptedByte;

    while (read(inputFileFD, &inputByte, sizeof(inputByte)) > 0) {
        encryptByte(&inputByte);
        write(outputFileFD, &encryptedByte, sizeof(encryptedByte));
    }

    close(inputFileFD);
    close(outputFileFD);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <inputFilePath> <outputFilePath>\n", argv[0]);
        return EXIT_FAILURE;
    }

    encryptFile(argv[1], argv[2]);
    printf("File encrypted successfully!\n");

    return EXIT_SUCCESS;
}