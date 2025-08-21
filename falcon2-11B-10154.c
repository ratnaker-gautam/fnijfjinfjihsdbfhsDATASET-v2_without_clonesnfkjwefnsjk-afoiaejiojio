//Falcon2-11B DATASET v1.0 Category: Antivirus scanner ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

struct FileHeader {
    char name[32];
    int size;
};

struct Virus {
    char name[32];
    int size;
};

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <file to scan>\n", argv[0]);
        return 1;
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        perror("Error opening file");
        return 1;
    }

    struct stat st;
    if (fstat(fd, &st) == -1) {
        perror("Error statting file");
        return 1;
    }

    struct FileHeader header;
    struct Virus virus;
    int fileSize = st.st_size;

    if (fileSize < 1000) {
        printf("File too small to scan (%d bytes)\n", fileSize);
        return 1;
    }

    read(fd, &header, sizeof(header));
    if (strncmp(header.name, "virus", 6)) {
        printf("Not a virus file\n");
        return 1;
    }

    read(fd, &virus, sizeof(virus));

    if (virus.size > 1000) {
        printf("Virus file too large to scan (%d bytes)\n", virus.size);
        return 1;
    }

    if (strncmp(virus.name, "antivirus", 8)) {
        printf("Not an antivirus file\n");
        return 1;
    }

    printf("File scanned successfully\n");
    return 0;
}