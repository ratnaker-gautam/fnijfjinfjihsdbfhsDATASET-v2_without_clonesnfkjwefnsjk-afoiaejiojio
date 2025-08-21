//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_FILE_NAME 1024
#define MAX_BUFFER_SIZE 1024

struct file_header {
    char magic[4];
    int version;
    int num_files;
};

struct file_entry {
    char name[MAX_FILE_NAME];
    int size;
    int offset;
};

void read_file_header(int fd, struct file_header *header) {
    lseek(fd, 0, SEEK_SET);
    read(fd, header, sizeof(struct file_header));
}

void read_file_entries(int fd, struct file_entry *entries, int num_entries) {
    lseek(fd, sizeof(struct file_header), SEEK_SET);
    for (int i = 0; i < num_entries; i++) {
        read(fd, &entries[i], sizeof(struct file_entry));
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <image_file>\n", argv[0]);
        exit(1);
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    struct file_header header;
    read_file_header(fd, &header);

    if (strncmp(header.magic, "IMG2", 4)!= 0 || header.version!= 0) {
        printf("Error: invalid image file.\n");
        exit(1);
    }

    int num_entries = header.num_files;
    struct file_entry *entries = malloc(num_entries * sizeof(struct file_entry));
    if (entries == NULL) {
        printf("Error: could not allocate memory.\n");
        exit(1);
    }

    read_file_entries(fd, entries, num_entries);

    printf("File Name\tSize\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s\t%d\n", entries[i].name, entries[i].size);
    }

    free(entries);
    close(fd);

    return 0;
}