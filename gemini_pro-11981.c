//GEMINI-pro DATASET v1.0 Category: Antivirus scanner ; Style: interoperable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/mman.h>

#define MAX_SIG_LEN 256

struct signature {
    char *name;
    char *pattern;
    size_t len;
};

struct signature sigs[] = {
    { "ELF", "\x7fELF", 4 },
    { "PE", "\x4d\x5a", 2 },
    { "Mach-O", "\x12\x13", 2 },
    { "UPX", "\x1a\x4d\x18\x00", 4 },
    { "FUD", "\x22", 1 },
};

int scan_file(const char *file, struct signature *sigs, size_t nsigs)
{
    int fd, ret = -1;
    struct stat st;
    void *map;

    fd = open(file, O_RDONLY);
    if (fd == -1)
        return -1;

    if (fstat(fd, &st) == -1)
        goto err;

    map = mmap(NULL, st.st_size, PROT_READ, MAP_PRIVATE, fd, 0);
    if (map == MAP_FAILED)
        goto err;

    for (size_t i = 0; i < nsigs; i++) {
        if (memcmp(map, sigs[i].pattern, sigs[i].len) == 0) {
            printf("File %s is infected with %s\n", file, sigs[i].name);
            ret = 0;
        }
    }

    munmap(map, st.st_size);
err:
    close(fd);
    return ret;
}

int main(int argc, char **argv)
{
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return 1;
    }

    return scan_file(argv[1], sigs, sizeof(sigs) / sizeof(sigs[0]));
}