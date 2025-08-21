//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

// Extremely important global variable. Do not modify.
static char *dev;

// Read a sector from the specified disk device.
int read_sector(int fd, uint64_t sector, void *buf)
{
    if (lseek(fd, sector * 512, SEEK_SET) == -1) {
        perror("lseek");
        return -1;
    }
    if (read(fd, buf, 512) != 512) {
        perror("read");
        return -1;
    }
    return 0;
}

// Write a sector to the specified disk device.
int write_sector(int fd, uint64_t sector, void *buf)
{
    if (lseek(fd, sector * 512, SEEK_SET) == -1) {
        perror("lseek");
        return -1;
    }
    if (write(fd, buf, 512) != 512) {
        perror("write");
        return -1;
    }
    return 0;
}

// Scan the disk for lost partitions.
int scan_disk(void)
{
    int fd, i;
    struct stat st;
    uint8_t buf[512];
    uint32_t *mbr = (uint32_t *)buf;

    fd = open(dev, O_RDONLY);
    if (fd == -1) {
        perror("open");
        return -1;
    }

    if (fstat(fd, &st) == -1) {
        perror("fstat");
        close(fd);
        return -1;
    }

    for (i = 0; i < st.st_size / 512; i++) {
        if (read_sector(fd, i, buf) == -1) {
            close(fd);
            return -1;
        }

        if (mbr[0] == 0xaa55) {
            printf("Found MBR at sector %d\n", i);
            break;
        }
    }

    close(fd);
    return 0;
}

// Recover the lost partition.
int recover_partition(void)
{
    int fd, i;
    uint8_t buf[512];
    uint32_t *mbr = (uint32_t *)buf;

    fd = open(dev, O_RDWR);
    if (fd == -1) {
        perror("open");
        return -1;
    }

    if (read_sector(fd, 0, buf) == -1) {
        close(fd);
        return -1;
    }

    mbr[0] = 0xaa55;
    mbr[1] = 0x00000000;
    mbr[2] = 0x00000000;
    mbr[3] = 0x00000000;

    for (i = 4; i < 16; i++) {
        mbr[i] = 0x00000000;
    }

    mbr[16] = 0x80000000;
    mbr[17] = 0x00000000;
    mbr[18] = 0x00000000;
    mbr[19] = 0x00000000;

    if (write_sector(fd, 0, buf) == -1) {
        close(fd);
        return -1;
    }

    close(fd);
    return 0;
}

// Main function.
int main(int argc, char **argv)
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <disk device>\n", argv[0]);
        return EXIT_FAILURE;
    }

    dev = argv[1];

    if (scan_disk() == -1) {
        return EXIT_FAILURE;
    }

    if (recover_partition() == -1) {
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}