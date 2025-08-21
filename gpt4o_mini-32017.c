//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>

#define BLOCK_SIZE 512
#define DATA_BLOCKS 1024
#define BACKUP_FILE "recovered_data.txt"

void recover_data(char *device_name) {
    int fd = open(device_name, O_RDONLY);
    if (fd < 0) {
        perror("Error opening device");
        exit(EXIT_FAILURE);
    }

    char block[BLOCK_SIZE];
    size_t blocks_read = 0;
    FILE *backup = fopen(BACKUP_FILE, "w");
    if (!backup) {
        perror("Error creating backup file");
        close(fd);
        exit(EXIT_FAILURE);
    }

    printf("Starting recovery process...\n");
    
    while (blocks_read < DATA_BLOCKS) {
        ssize_t bytes = read(fd, block, BLOCK_SIZE);
        if (bytes < 0) {
            perror("Error reading block");
            break;
        }
        if (bytes == 0) {
            break;  // End of file
        }
        
        // Write the block to the backup file
        fwrite(block, sizeof(char), bytes, backup);
        blocks_read++;
        
        // Progress report
        if (blocks_read % 100 == 0) {
            printf("Recovered %zu blocks...\n", blocks_read);
        }
    }

    fclose(backup);
    close(fd);
    printf("Recovery process completed. Data saved to %s\n", BACKUP_FILE);
}

void print_usage(const char *prog_name) {
    printf("Usage: %s <device_name>\n", prog_name);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    recover_data(argv[1]);
    return EXIT_SUCCESS;
}