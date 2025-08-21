//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOCK_SIZE 512 // size of each block to be read

// function to read block from disk into buffer
int read_block(FILE *disk, char *buffer, int block_num) {
    fseek(disk, block_num * BLOCK_SIZE, SEEK_SET);
    fread(buffer, BLOCK_SIZE, 1, disk);
    return 0;
}

// function to write block from buffer to disk
int write_block(FILE *disk, char *buffer, int block_num) {
    fseek(disk, block_num * BLOCK_SIZE, SEEK_SET);
    fwrite(buffer, BLOCK_SIZE, 1, disk);
    return 0;
}

// function to check if block is valid
int check_block(char *buffer) {
    int i;
    for (i = 0; i < BLOCK_SIZE; i++) {
        if (buffer[i]!= 0xff) {
            return 0; // block is not valid
        }
    }
    return 1; // block is valid
}

// function to recover data from disk
int recover_data(FILE *disk) {
    char buffer[BLOCK_SIZE];
    int i, j, valid_blocks = 0, data_blocks = 0;

    // read each block and check if it is valid
    for (i = 0; i < 100; i++) {
        read_block(disk, buffer, i);
        if (check_block(buffer)) {
            valid_blocks++;
        }
    }

    // recover data from valid blocks
    for (i = 0; i < valid_blocks; i++) {
        read_block(disk, buffer, i);
        for (j = 0; j < BLOCK_SIZE; j++) {
            if (buffer[j]!= 0xff) {
                printf("%c", buffer[j]); // print character if not 0xff
            }
        }
    }

    return 0;
}

int main() {
    FILE *disk;
    disk = fopen("disk.bin", "r+b");
    if (disk == NULL) {
        printf("Error opening disk file.\n");
        exit(1);
    }
    recover_data(disk);
    fclose(disk);
    return 0;
}