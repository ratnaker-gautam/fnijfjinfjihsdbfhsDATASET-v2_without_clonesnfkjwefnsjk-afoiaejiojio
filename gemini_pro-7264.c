//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define BLOCK_SIZE 512
#define MAX_BLOCKS 1024

typedef struct {
    int block_number;
    char data[BLOCK_SIZE];
} block;

block blocks[MAX_BLOCKS];
int num_blocks = 0;

void read_blocks(char *filename) {
    int fd = open(filename, O_RDONLY);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    int block_number = 0;
    while (read(fd, &blocks[block_number], BLOCK_SIZE) > 0) {
        block_number++;
    }
    close(fd);

    num_blocks = block_number;
}

void write_blocks(char *filename) {
    int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    for (int i = 0; i < num_blocks; i++) {
        write(fd, &blocks[i], BLOCK_SIZE);
    }
    close(fd);
}

void analyze_blocks() {
    int num_valid_blocks = 0;
    int num_invalid_blocks = 0;
    int num_empty_blocks = 0;

    for (int i = 0; i < num_blocks; i++) {
        if (blocks[i].block_number == 0) {
            num_empty_blocks++;
        } else if (blocks[i].block_number > 0 && blocks[i].block_number < num_blocks) {
            num_valid_blocks++;
        } else {
            num_invalid_blocks++;
        }
    }

    printf("Number of valid blocks: %d\n", num_valid_blocks);
    printf("Number of invalid blocks: %d\n", num_invalid_blocks);
    printf("Number of empty blocks: %d\n", num_empty_blocks);
}

void recover_data(char *filename) {
    int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    for (int i = 0; i < num_blocks; i++) {
        if (blocks[i].block_number > 0 && blocks[i].block_number < num_blocks) {
            write(fd, &blocks[i].data, BLOCK_SIZE);
        }
    }
    close(fd);
}

int main(int argc, char **argv) {
    if (argc != 3) {
        printf("Usage: %s <input file> <output file>\n", argv[0]);
        exit(1);
    }

    read_blocks(argv[1]);
    analyze_blocks();
    recover_data(argv[2]);

    return 0;
}