//Falcon2-11B DATASET v1.0 Category: Antivirus scanner ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/mman.h>

#define BUFFER_SIZE (1024*1024)

void scan_file(const char* file_path, char* buffer) {
    // Open file
    int fd = open(file_path, O_RDONLY);
    if (fd < 0) {
        perror("Error opening file");
        return;
    }

    // Map file to memory
    char* mapped_file = mmap(NULL, BUFFER_SIZE, PROT_READ, MAP_PRIVATE, fd, 0);
    if (mapped_file == MAP_FAILED) {
        perror("Error mapping file");
        return;
    }

    // Scan file for viruses
    for (int i = 0; i < BUFFER_SIZE; i++) {
        if (buffer[i] == 'V' && buffer[i+1] == 'I' && buffer[i+2] == 'R' && buffer[i+3] == 'U' && buffer[i+4] == 'S') {
            // Found virus
            printf("Virus detected in file: %s\n", file_path);
            break;
        }
    }

    // Unmap file
    munmap(mapped_file, BUFFER_SIZE);
    close(fd);
}

int main(int argc, char* argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <file_path>\n", argv[0]);
        return 1;
    }

    char* file_path = argv[1];
    char buffer[BUFFER_SIZE];
    scan_file(file_path, buffer);

    return 0;
}