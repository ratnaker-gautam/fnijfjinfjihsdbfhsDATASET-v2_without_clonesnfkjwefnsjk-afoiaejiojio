//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <errno.h>
#include <string.h>

#define BUFFER_SIZE 4096

typedef struct {
    char name[256];
    int size;
    int inode_number;
    int is_deleted;
} FileEntry;

void print_file_entries(FileEntry* entries, int num_entries) {
    printf("File Entries:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s\t%d\t%d\t%d\n", entries[i].name, entries[i].size, entries[i].inode_number, entries[i].is_deleted);
    }
}

int is_deleted(char* name, FileEntry* entries, int num_entries) {
    for (int i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0 && entries[i].is_deleted == 1) {
            return 1;
        }
    }
    return 0;
}

int main() {
    int fd = open("/dev/sda1", O_RDONLY);
    if (fd == -1) {
        printf("Error opening disk\n");
        return 1;
    }

    struct stat stat_buf;
    if (fstat(fd, &stat_buf) == -1) {
        printf("Error getting disk size\n");
        return 1;
    }

    int num_entries = stat_buf.st_size / sizeof(FileEntry);
    FileEntry* entries = malloc(num_entries * sizeof(FileEntry));
    if (entries == NULL) {
        printf("Error allocating memory for entries\n");
        return 1;
    }

    if (read(fd, entries, num_entries * sizeof(FileEntry))!= num_entries * sizeof(FileEntry)) {
        printf("Error reading entries from disk\n");
        return 1;
    }

    close(fd);

    printf("Recovered Files:\n");
    for (int i = 0; i < num_entries; i++) {
        if (entries[i].is_deleted == 0) {
            printf("%s\t%d\t%d\n", entries[i].name, entries[i].size, entries[i].inode_number);
        }
    }

    free(entries);
    return 0;
}