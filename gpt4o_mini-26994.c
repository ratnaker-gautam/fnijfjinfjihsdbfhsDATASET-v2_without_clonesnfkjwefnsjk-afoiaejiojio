//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

#define BUFFER_SIZE 512
#define MAGIC_NUMBER 0xDEADBEEF

typedef struct {
    unsigned int magic;
    unsigned int size;
    unsigned char data[BUFFER_SIZE];
} DataBlock;

void displayHelp() {
    printf("Data Recovery Tool\n");
    printf("Usage: recover <device> <output_file>\n");
    printf("Example: recover /dev/sdb /tmp/recovered_data.bin\n");
}

int recoverData(const char *device, const char *outputFile) {
    int fd = open(device, O_RDONLY);
    if (fd < 0) {
        perror("Failed to open device");
        return -1;
    }

    int outFd = open(outputFile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (outFd < 0) {
        perror("Failed to open output file");
        close(fd);
        return -1;
    }

    DataBlock block;
    ssize_t bytesRead;
    int recoveredBlocks = 0;

    while ((bytesRead = read(fd, &block, sizeof(DataBlock))) > 0) {
        if (block.magic == MAGIC_NUMBER) {
            write(outFd, block.data, block.size);
            recoveredBlocks++;
        }
    }

    if (bytesRead < 0) {
        perror("Read error");
    }

    printf("Successfully recovered %d block(s) of data.\n", recoveredBlocks);

    close(fd);
    close(outFd);
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        displayHelp();
        return EXIT_FAILURE;
    }

    const char *device = argv[1];
    const char *outputFile = argv[2];

    if (recoverData(device, outputFile) != 0) {
        fprintf(stderr, "Data recovery failed.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}