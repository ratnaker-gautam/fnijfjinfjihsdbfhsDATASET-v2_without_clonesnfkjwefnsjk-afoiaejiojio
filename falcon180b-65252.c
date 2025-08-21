//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <string.h>

#define BUF_SIZE 1024

struct file_header {
    char magic[4];
    int num_files;
};

struct file_info {
    char name[100];
    int size;
    char data[100];
};

int main(int argc, char *argv[]) {
    int fd, i, j, k;
    char buffer[BUF_SIZE];
    struct file_header header;
    struct file_info *files;

    if (argc!= 2) {
        printf("Usage:./program <filename>\n");
        exit(1);
    }

    fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        printf("Error opening file\n");
        exit(1);
    }

    read(fd, buffer, BUF_SIZE);
    close(fd);

    memcpy(&header, buffer, sizeof(struct file_header));

    if (strcmp(header.magic, "DATA")!= 0) {
        printf("Invalid file format\n");
        exit(1);
    }

    files = malloc(header.num_files * sizeof(struct file_info));

    fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        printf("Error opening file\n");
        exit(1);
    }

    for (i = 0; i < header.num_files; i++) {
        read(fd, buffer, BUF_SIZE);

        memcpy(&(files[i].size), buffer, sizeof(int));
        memcpy(&(files[i].name), buffer + sizeof(int), strlen(buffer + sizeof(int)));
        memcpy(&(files[i].data), buffer + sizeof(int) + strlen(buffer + sizeof(int)) + 1, files[i].size);
    }

    close(fd);

    printf("File Name\t\tFile Size\n");
    for (i = 0; i < header.num_files; i++) {
        printf("%s\t\t%d\n", files[i].name, files[i].size);
    }

    for (i = 0; i < header.num_files; i++) {
        printf("File %d:\n%s\n", i + 1, files[i].data);
    }

    free(files);

    return 0;
}