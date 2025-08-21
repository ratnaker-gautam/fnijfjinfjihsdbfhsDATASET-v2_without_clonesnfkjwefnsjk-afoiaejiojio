//MISTRAL-7B DATASET v1.0 Category: RAM usage monitor ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/sysinfo.h>

#define HEAP_SIZE_FILE "/tmp/heap_size.txt"
#define BUF_SIZE 1024

typedef struct heap_info {
    off_t start;
    size_t size;
} heap_info_t;

void print_heap_info() {
    int fd = open(HEAP_SIZE_FILE, O_RDONLY);
    if (fd < 0) {
        perror("Error opening heap size file");
        exit(EXIT_FAILURE);
    }

    char buf[BUF_SIZE];
    ssize_t n = read(fd, buf, BUF_SIZE);
    if (n < 0) {
        perror("Error reading heap size file");
        exit(EXIT_FAILURE);
    }

    heap_info_t *info = (heap_info_t *)buf;
    printf("\nCurrent heap usage:\n");
    printf("--------------------\n");
    printf("Address       Size   %s\n", "------ ---- -------------------\n");
    printf("0x%p        %ld bytes %s\n", info, info->size, "Currently allocated heap memory");

    close(fd);
}

int main(int argc, char *argv[]) {
    setvbuf(stdout, NULL, _IONBF, 0); // disable buffering for stdout

    printf("\n-------------------------\n");
    printf("| Inquisitive Heap Usage |");
    printf("|       Monitor         |\n");
    printf("-------------------------\n");

    while (1) {
        print_heap_info();
        sleep(1);
    }

    return EXIT_SUCCESS;
}