//MISTRAL-7B DATASET v1.0 Category: File Encyptor ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define KEY "RosettaCodeIsAwesome!"
#define BLOCK_SIZE 8

void encryptFile(char *inputFile, char *outputFile) {
    int fdInput, fdOutput, i, j;
    char buffer[BLOCK_SIZE], keyBuffer[BLOCK_SIZE];
    unsigned char keyByte[strlen(KEY)];

    // Initialize key buffer
    for (i = 0; i < strlen(KEY); i++) {
        keyByte[i] = KEY[i];
    }

    fdInput = open(inputFile, O_RDONLY);
    fdOutput = open(outputFile, O_WRONLY | O_CREAT | O_TRUNC, 0644);

    if (fdInput < 0 || fdOutput < 0) {
        perror("Error opening files");
        exit(1);
    }

    while (read(fdInput, buffer, BLOCK_SIZE) > 0) {
        for (i = 0; i < BLOCK_SIZE; i++) {
            for (j = 0; j < strlen(KEY); j++) {
                keyBuffer[i] = buffer[i] ^ keyByte[j % strlen(KEY)];
            }

            write(fdOutput, keyBuffer, BLOCK_SIZE);
        }
    }

    close(fdInput);
    close(fdOutput);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    encryptFile(argv[1], argv[2]);
    printf("File '%s' encrypted successfully to '%s'\n", argv[1], argv[2]);

    return 0;
}