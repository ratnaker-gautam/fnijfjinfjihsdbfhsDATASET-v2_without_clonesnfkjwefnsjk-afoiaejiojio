//MISTRAL-7B DATASET v1.0 Category: Data recovery tool ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/time.h>

#define BLOCK_SIZE 512
#define BUF_SIZE 1024

typedef struct {
    char name[11];
    char ext[3];
    unsigned short first_cluster;
    unsigned short file_size;
} file_entry;

void fatal(const char *msg) {
    perror(msg);
    exit(1);
}

int is_valid_file_entry(file_entry *entry) {
    return (entry->file_size != 0 && entry->first_cluster != 0);
}

void print_entry(file_entry *entry) {
    printf("%s.%s  Size: %d Cluster: %d\n", entry->name, entry->ext, entry->file_size, entry->first_cluster);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <device>\n", argv[0]);
        exit(1);
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd < 0)
        fatal("Cannot open device");

    char buf[BLOCK_SIZE];
    char *disk_base = malloc(BLOCK_SIZE * 1024); // 1MB buffer

    struct stat st;
    fstat(fd, &st);

    int sectors = st.st_size / BLOCK_SIZE;
    int sectors_to_read = sectors;

    int offset = 0;
    int i = 0;

    while (i < sectors_to_read) {
        read(fd, buf, BLOCK_SIZE);

        file_entry *entry = (file_entry *)(buf + 22);
        while (offset < BLOCK_SIZE && is_valid_file_entry(entry)) {
            print_entry(entry);
            offset += sizeof(file_entry);
            entry = (file_entry *)(buf + offset);
        }

        i++;
        if (i % 100 == 0)
            printf("\n");
    }

    free(disk_base);
    close(fd);

    printf("Done. Press enter to exit.\n");
    getchar();

    return 0;
}