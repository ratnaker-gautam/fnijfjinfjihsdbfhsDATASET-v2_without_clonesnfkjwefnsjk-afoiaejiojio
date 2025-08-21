//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define SECTOR_SIZE 512
#define MAX_FILES 100
#define FILE_NAME_LEN 256

typedef struct {
    char name[FILE_NAME_LEN];
    long offset;
    size_t size;
} FileEntry;

typedef struct {
    FileEntry entries[MAX_FILES];
    int count;
} FileList;

void print_usage() {
    printf("Usage: ./data_recovery_tool <disk_image>\n");
}

int load_disk_image(const char *filename, char **buffer, size_t *size) {
    int fd = open(filename, O_RDONLY);
    if (fd < 0) {
        perror("Failed to open disk image");
        return -1;
    }
    
    // Seek to get the size of the disk
    off_t file_size = lseek(fd, 0, SEEK_END);
    if (file_size < 0) {
        perror("Failed to seek disk image");
        close(fd);
        return -1;
    }
    
    *size = file_size;
    *buffer = malloc(file_size);
    if (!*buffer) {
        perror("Memory allocation failed");
        close(fd);
        return -1;
    }

    lseek(fd, 0, SEEK_SET);
    if (read(fd, *buffer, file_size) != file_size) {
        perror("Failed to read disk image");
        close(fd);
        free(*buffer);
        return -1;
    }

    close(fd);
    return 0;
}

void parse_file_entries(char *buffer, size_t size, FileList *file_list) {
    // For the sake of simplicity, let's assume files are delimited by 0x1A (ASCII SUB character)
    char *ptr = buffer;
    while (ptr < buffer + size && file_list->count < MAX_FILES) {
        if (*ptr == 0x1A) {
            ptr++;  // Skip the delimiter
            continue;
        }
        
        // Extract file name
        snprintf(file_list->entries[file_list->count].name, FILE_NAME_LEN, "recovered_file_%d.bin", file_list->count);
        
        // Assume the size of the file can be inferred from consecutive non-delimiter bytes
        file_list->entries[file_list->count].offset = ptr - buffer;
        file_list->entries[file_list->count].size = 0;

        // Count the size until the next delimiter
        while (ptr < buffer + size && *ptr != 0x1A) {
            file_list->entries[file_list->count].size++;
            ptr++;
        }
        
        file_list->count++;
    }
}

void recover_files(const char *disk_image, FileList *file_list) {
    for (int i = 0; i < file_list->count; i++) {
        char output_file_name[FILE_NAME_LEN];
        snprintf(output_file_name, FILE_NAME_LEN, "%s/%s", disk_image, file_list->entries[i].name);
        
        int fd = open(output_file_name, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd < 0) {
            perror("Failed to open output file");
            continue;
        }

        write(fd, disk_image + file_list->entries[i].offset, file_list->entries[i].size);
        close(fd);
        printf("Recovered %s, Size: %zu bytes\n", output_file_name, file_list->entries[i].size);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_usage();
        return EXIT_FAILURE;
    }

    char *disk_image_buffer;
    size_t disk_image_size;

    if (load_disk_image(argv[1], &disk_image_buffer, &disk_image_size) < 0) {
        return EXIT_FAILURE;
    }
    
    FileList file_list;
    memset(&file_list, 0, sizeof(file_list)); // Initialize file entries list
    parse_file_entries(disk_image_buffer, disk_image_size, &file_list);

    // Recover files
    recover_files(disk_image_buffer, &file_list);

    free(disk_image_buffer);
    return EXIT_SUCCESS;
}