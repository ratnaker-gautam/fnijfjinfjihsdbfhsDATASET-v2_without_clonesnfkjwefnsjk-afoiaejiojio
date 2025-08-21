//GEMINI-pro DATASET v1.0 Category: Metadata Extractor ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    struct stat file_stat;
    if (stat(argv[1], &file_stat) != 0) {
        perror("stat");
        return EXIT_FAILURE;
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        perror("open");
        return EXIT_FAILURE;
    }

    void *addr = mmap(NULL, file_stat.st_size, PROT_READ, MAP_PRIVATE, fd, 0);
    if (addr == MAP_FAILED) {
        perror("mmap");
        return EXIT_FAILURE;
    }

    // Extract metadata from the file
    printf("File size: %ld\n", file_stat.st_size);
    printf("Creation time: %ld\n", file_stat.st_ctime);
    printf("Modification time: %ld\n", file_stat.st_mtime);
    printf("Access time: %ld\n", file_stat.st_atime);
    printf("File mode: %d\n", file_stat.st_mode);
    printf("File owner: %d\n", file_stat.st_uid);
    printf("File group: %d\n", file_stat.st_gid);
    printf("File number of links: %d\n", file_stat.st_nlink);

    // Unmap the file from memory
    if (munmap(addr, file_stat.st_size) == -1) {
        perror("munmap");
        return EXIT_FAILURE;
    }

    // Close the file
    if (close(fd) == -1) {
        perror("close");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}