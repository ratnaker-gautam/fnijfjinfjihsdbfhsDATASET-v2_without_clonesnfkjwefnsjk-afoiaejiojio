//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_SIZE (1024*1024*100)
#define BLOCK_SIZE 512

typedef struct {
    FILE *f;
    unsigned char buffer[BLOCK_SIZE];
    int offset;
} FileData;

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s [file to recover] [output file]\n", argv[0]);
        return 1;
    }

    FILE *inputFile = fopen(argv[1], "rb");
    if (inputFile == NULL) {
        printf("Error opening input file\n");
        return 1;
    }

    FileData fd;
    fd.f = inputFile;
    fd.offset = 0;

    FILE *outputFile = fopen(argv[2], "wb");
    if (outputFile == NULL) {
        printf("Error opening output file\n");
        fclose(inputFile);
        return 1;
    }

    int fileSize = 0;
    while (fileSize < MAX_FILE_SIZE) {
        int bytesRead = fread(fd.buffer, 1, BLOCK_SIZE, inputFile);
        if (bytesRead <= 0) {
            break;
        }

        int i = 0;
        while (i < bytesRead) {
            if (fd.buffer[i] == 0x00) {
                // found end of file
                break;
            }
            fwrite(&fd.buffer[i], 1, 1, outputFile);
            i++;
        }

        fileSize += bytesRead;
    }

    fclose(inputFile);
    fclose(outputFile);

    return 0;
}