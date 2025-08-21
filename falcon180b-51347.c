//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

#define MAX_FILE_SIZE (100 * 1024 * 1024) // 100MB

typedef struct {
    char magic[4];
    int version;
    int num_entries;
    int entry_size;
    int num_deleted_entries;
    int deleted_entry_size;
    int num_deleted_files;
    int deleted_file_size;
} DirectoryHeader;

typedef struct {
    char filename[256];
    int size;
    int is_deleted;
} FileEntry;

void print_usage() {
    printf("Usage:./data_recovery <device>\n");
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        print_usage();
        return 1;
    }

    int device = open(argv[1], O_RDONLY);
    if (device == -1) {
        printf("Error: could not open device.\n");
        return 1;
    }

    DirectoryHeader header;
    memset(&header, 0, sizeof(header));

    lseek(device, 0, SEEK_SET);
    read(device, &header, sizeof(header));

    if (memcmp(header.magic, "FAT", 4)!= 0) {
        printf("Error: invalid file system.\n");
        close(device);
        return 1;
    }

    int entry_size = header.entry_size;
    int num_entries = header.num_entries;

    FileEntry *entries = malloc(num_entries * sizeof(FileEntry));
    memset(entries, 0, num_entries * sizeof(FileEntry));

    lseek(device, header.num_deleted_entries * entry_size, SEEK_SET);
    for (int i = 0; i < num_entries; i++) {
        read(device, &entries[i], entry_size);

        if (entries[i].is_deleted == 0) {
            char path[256];
            snprintf(path, sizeof(path), "%s/%s", argv[1], entries[i].filename);

            int file = open(path, O_RDONLY);
            if (file == -1) {
                printf("Error: could not open file '%s'.\n", entries[i].filename);
                free(entries);
                close(device);
                return 1;
            }

            int size = lseek(file, 0, SEEK_END);
            lseek(file, 0, SEEK_SET);

            char *buffer = malloc(size);
            read(file, buffer, size);
            close(file);

            FILE *output = fopen(entries[i].filename, "wb");
            if (output == NULL) {
                printf("Error: could not create output file '%s'.\n", entries[i].filename);
                free(buffer);
                free(entries);
                close(device);
                return 1;
            }

            fwrite(buffer, 1, size, output);
            fclose(output);

            printf("Recovered file: %s\n", entries[i].filename);
        }
    }

    free(entries);
    close(device);

    return 0;
}