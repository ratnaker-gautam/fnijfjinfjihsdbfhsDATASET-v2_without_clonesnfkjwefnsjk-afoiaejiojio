//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>

typedef struct {
    char magic[2];
    int version;
    int num_entries;
    struct entry {
        int inode;
        int size;
        char name[256];
    } entries[100];
} ext2_superblock;

typedef struct {
    int inode;
    int size;
    char name[256];
} directory_entry;

int main() {
    int fd;
    ext2_superblock sb;
    directory_entry de;
    char buffer[4096];
    int count;

    fd = open("/dev/sda1", O_RDONLY);
    if (fd < 0) {
        printf("Error opening device\n");
        return 1;
    }

    if (read(fd, &sb, sizeof(sb))!= sizeof(sb)) {
        printf("Error reading superblock\n");
        return 1;
    }

    if (sb.magic[0]!= 0x53 || sb.magic[1]!= 0xEF) {
        printf("Invalid superblock magic\n");
        return 1;
    }

    printf("Superblock version: %d\n", sb.version);
    printf("Number of entries: %d\n", sb.num_entries);

    for (int i = 0; i < sb.num_entries; i++) {
        directory_entry de;
        if (read(fd, &de, sizeof(de))!= sizeof(de)) {
            printf("Error reading directory entry\n");
            return 1;
        }

        if (de.inode == 0) {
            continue;
        }

        if (de.inode == 2) {
            printf("Found lost+found directory\n");
        }

        sprintf(buffer, "/lost+found/%s", de.name);
        if (mkdir(buffer, 0777) < 0) {
            printf("Error creating directory\n");
            return 1;
        }

        sprintf(buffer, "/lost+found/%s/%s", de.name, de.name);
        if (mkdir(buffer, 0777) < 0) {
            printf("Error creating directory\n");
            return 1;
        }
    }

    close(fd);
    return 0;
}