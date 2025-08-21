//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

#define BLOCK_SIZE 512
#define MAGIC_NUMBER 0xDEADBEEF

typedef struct {
    unsigned int magic;
    char filename[256];
    char data[BLOCK_SIZE - sizeof(unsigned int) - sizeof(char[256])];
} FileBlock;

void print_error(const char *msg) {
    perror(msg);
}

int recover_files(const char *device) {
    int fd = open(device, O_RDONLY);
    if (fd < 0) {
        print_error("Failed to open device");
        return -1;
    }

    FileBlock block;
    size_t bytesRead;
    int fileCounter = 0;

    while ((bytesRead = read(fd, &block, BLOCK_SIZE)) > 0) {
        if (block.magic == MAGIC_NUMBER) {
            fileCounter++;
            FILE *outputFile = fopen(block.filename, "wb");
            if (outputFile == NULL) {
                print_error("Failed to open output file");
                continue;
            }

            fwrite(block.data, 1, BLOCK_SIZE - sizeof(block.magic) - sizeof(block.filename), outputFile);
            fclose(outputFile);
            printf("Recovered file: %s\n", block.filename);
        }
    }

    if (bytesRead < 0) {
        print_error("Error reading from device");
    }

    close(fd);
    return fileCounter;
}

void usage(const char *programName) {
    fprintf(stderr, "Usage: %s <device>\n", programName);
    fprintf(stderr, "Example: %s /dev/sdb1\n", programName);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        usage(argv[0]);
        return EXIT_FAILURE;
    }

    const char *device = argv[1];
    int recoveredFiles = recover_files(device);

    if (recoveredFiles >= 0) {
        printf("Total files recovered: %d\n", recoveredFiles);
    } else {
        printf("No files recovered.\n");
    }

    return EXIT_SUCCESS;
}