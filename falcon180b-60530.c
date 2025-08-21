//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

#define BLOCK_SIZE 512
#define DATA_FILE "data.txt"
#define LOG_FILE "log.txt"

// Function to read a block from a file
void read_block(int fd, int block_num, char *buffer) {
    lseek(fd, block_num * BLOCK_SIZE, SEEK_SET);
    read(fd, buffer, BLOCK_SIZE);
}

// Function to write a block to a file
void write_block(int fd, int block_num, char *buffer) {
    lseek(fd, block_num * BLOCK_SIZE, SEEK_SET);
    write(fd, buffer, BLOCK_SIZE);
}

// Function to recover data from a corrupted file
void recover_data(int fd) {
    char buffer[BLOCK_SIZE];
    FILE *log_file = fopen(LOG_FILE, "a");

    // Read the first block to check if it is valid
    read_block(fd, 0, buffer);
    if (buffer[0]!= '\0') {
        fprintf(log_file, "Block 0 is valid\n");
        write_block(fd, 0, buffer);
    } else {
        fprintf(log_file, "Block 0 is corrupted\n");
    }

    // Read the rest of the blocks and recover data if possible
    for (int i = 1; i < 10; i++) {
        read_block(fd, i, buffer);
        if (buffer[0] == '\0') {
            fprintf(log_file, "Block %d is corrupted\n", i);
        } else {
            fprintf(log_file, "Block %d is valid\n", i);
            write_block(fd, i, buffer);
        }
    }

    fclose(log_file);
}

int main() {
    int fd = open(DATA_FILE, O_RDWR);
    if (fd == -1) {
        printf("Error opening file\n");
        return 1;
    }

    recover_data(fd);

    close(fd);
    return 0;
}