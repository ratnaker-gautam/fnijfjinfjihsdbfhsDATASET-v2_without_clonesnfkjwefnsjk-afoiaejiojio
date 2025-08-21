//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/mman.h>

#define PAGE_SIZE 4096

void *map_file(int fd, size_t len) {
    void *ptr = mmap(NULL, len, PROT_READ, MAP_SHARED, fd, 0);
    if (ptr == MAP_FAILED) {
        perror("mmap");
        exit(1);
    }
    return ptr;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return 1;
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        perror("open");
        return 1;
    }

    struct stat st;
    if (fstat(fd, &st) == -1) {
        perror("fstat");
        close(fd);
        return 1;
    }

    size_t len = st.st_size;
    void *ptr = map_file(fd, len);

    printf("Mapped %zu bytes from file '%s'\n", len, argv[1]);

    int i;
    for (i = 0; i < len; i += PAGE_SIZE) {
        if (madvise(ptr + i, PAGE_SIZE, MADV_SEQUENTIAL) == -1) {
            perror("madvise");
            munmap(ptr, len);
            close(fd);
            return 1;
        }
    }

    munmap(ptr, len);
    close(fd);

    printf("Optimization complete\n");
    return 0;
}