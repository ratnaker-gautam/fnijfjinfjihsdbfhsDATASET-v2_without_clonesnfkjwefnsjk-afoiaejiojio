//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>

#define BLOCK_SIZE 512
#define RECOVERY_FILENAME "recovered_data.bin"

typedef struct {
    char name[32];
    unsigned int offset;
    unsigned int size;
} FileEntry;

void print_help() {
    printf("Data Recovery Tool\n");
    printf("- Usage: ./data_recovery_tool [disk_image]\n");
    printf("- This tool scans a disk image for recoverable data.\n");
    printf("- Found files will be written to %s\n", RECOVERY_FILENAME);
}

void recover_data(int disk_image_fd) {
    char buffer[BLOCK_SIZE];
    FILE *recovered_file = fopen(RECOVERY_FILENAME, "wb");

    if (!recovered_file) {
        perror("fopen");
        return;
    }

    // Example simple recovery logic
    while (read(disk_image_fd, buffer, BLOCK_SIZE) == BLOCK_SIZE) {
        if (buffer[0] == 'D' && buffer[1] == 'A' && buffer[2] == 'T' && buffer[3] == 'A') { // Dummy data signature
            fwrite(buffer, 1, BLOCK_SIZE, recovered_file);
            printf("Recovered data block at offset: %ld\n", lseek(disk_image_fd, 0, SEEK_CUR) - BLOCK_SIZE);
        }
    }

    fclose(recovered_file);
    printf("Recovery process completed. Recovered data can be found in %s\n", RECOVERY_FILENAME);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_help();
        return EXIT_FAILURE;
    }

    int disk_image_fd = open(argv[1], O_RDONLY);
    if (disk_image_fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    recover_data(disk_image_fd);
    close(disk_image_fd);
    
    return EXIT_SUCCESS;
}