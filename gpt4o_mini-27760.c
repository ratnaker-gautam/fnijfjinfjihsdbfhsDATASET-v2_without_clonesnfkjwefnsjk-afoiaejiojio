//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

#define BUFFER_SIZE 4096
#define MAGIC_NUMBER 0x12345678

typedef struct {
    int magic;
    int file_size;
    char filename[256];
    char file_data[BUFFER_SIZE];
} FileEntry;

void recover_files(const char *disk_image);
void read_file_entries(int fd);
void extract_file(FileEntry *entry);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <disk_image>\n", argv[0]);
        return EXIT_FAILURE;
    }

    recover_files(argv[1]);
    return EXIT_SUCCESS;
}

void recover_files(const char *disk_image) {
    int fd = open(disk_image, O_RDONLY);
    if (fd < 0) {
        perror("Error opening disk image");
        exit(EXIT_FAILURE);
    }
    
    printf("Recovering files from: %s\n", disk_image);
    read_file_entries(fd);
    close(fd);
}

void read_file_entries(int fd) {
    FileEntry entry;
    while (read(fd, &entry, sizeof(FileEntry)) == sizeof(FileEntry)) {
        if (entry.magic == MAGIC_NUMBER) {
            printf("Found file: %s\n", entry.filename);
            extract_file(&entry);
        }
    }
}

void extract_file(FileEntry *entry) {
    char output_filename[260];
    snprintf(output_filename, sizeof(output_filename), "recovered_%s", entry->filename);
    
    FILE *output_file = fopen(output_filename, "wb");
    if (!output_file) {
        perror("Error creating output file");
        return;
    }
    
    fwrite(entry->file_data, 1, entry->file_size, output_file);
    printf("File %s extracted successfully!\n", output_filename);
    
    fclose(output_file);
}