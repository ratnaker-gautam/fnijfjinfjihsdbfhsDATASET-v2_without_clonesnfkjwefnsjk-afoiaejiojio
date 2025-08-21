//MISTRAL-7B DATASET v1.0 Category: RAM usage monitor ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/sysinfo.h>

#define RAM_FILE "/tmp/ramusage.txt"
#define BUF_SIZE 1024

struct ram_usage {
    struct stat stat;
    char used[BUF_SIZE];
};

void print_ram_usage() {
    int fd;
    struct stat st;
    struct ram_usage ru;

    fd = open(RAM_FILE, O_RDONLY);
    if (fd < 0) {
        perror("Error opening file");
        exit(1);
    }

    if (read(fd, &ru, sizeof(struct ram_usage)) != sizeof(struct ram_usage)) {
        perror("Error reading file");
        exit(1);
    }

    close(fd);

    printf("\nRAM USAGE:\n");
    printf("-----------\n");
    printf("Total: %lld bytes\n", (long long) ru.stat.st_size);
    printf("Used: %s bytes\n", ru.used);
    printf("Free: %lld bytes\n", (long long) ru.stat.st_size - strtoll(ru.used, NULL, 10));
}

void monitor_ram() {
    int fd;
    char *buf;
    struct stat st;

    fd = open(RAM_FILE, O_RDWR | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (fd < 0) {
        perror("Error opening file");
        exit(1);
    }

    buf = mmap(NULL, BUF_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
    if (buf == MAP_FAILED) {
        perror("Error mapping memory");
        exit(1);
    }

    while (1) {
        fstat(fileno(stdin), &st);
        sprintf(buf, "%lld", (long long) st.st_size);
        msync(buf, strlen(buf) + 1, MS_ASYNC);
        munmap(buf, BUF_SIZE);

        ftruncate(fd, st.st_size);
        write(fd, &st, sizeof(struct stat));
        fsync(fd);

        sleep(1);
    }

    munmap(buf, BUF_SIZE);
    close(fd);
}

int main() {
    while (1) {
        print_ram_usage();
        monitor_ram();
    }

    return 0;
}