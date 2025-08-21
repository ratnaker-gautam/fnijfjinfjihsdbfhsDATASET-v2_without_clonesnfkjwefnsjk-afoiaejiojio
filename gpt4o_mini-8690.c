//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <dirent.h>
#include <sys/stat.h>
#include <errno.h>

#define BLOCK_SIZE 512
#define RECOVERY_DIR "recovered_files"
#define MAGIC_NUMBER 0xDEADBEEF 

typedef struct {
    unsigned int magic_number;
    char filename[256];
    size_t filesize;
} FileHeader;

void create_recovery_directory() {
    struct stat st = {0};
    if (stat(RECOVERY_DIR, &st) == -1) {
        mkdir(RECOVERY_DIR, 0700);
    }
}

int recover_file(const char *disk_image, const char *output_dir, unsigned long offset) {
    int fd = open(disk_image, O_RDONLY);
    if (fd < 0) {
        perror("Failed to open disk image");
        return -1;
    }

    lseek(fd, offset, SEEK_SET);
    
    FileHeader header;
    if (read(fd, &header, sizeof(FileHeader)) < sizeof(FileHeader)) {
        perror("Failed to read file header");
        close(fd);
        return -1;
    }

    if (header.magic_number != MAGIC_NUMBER) {
        fprintf(stderr, "Invalid file header magic number at offset %lu\n", offset);
        close(fd);
        return -1;
    }

    char *file_buffer = malloc(header.filesize);
    if (file_buffer == NULL) {
        perror("Failed to allocate memory for file");
        close(fd);
        return -1;
    }

    if (read(fd, file_buffer, header.filesize) < header.filesize) {
        perror("Failed to read the file content");
        free(file_buffer);
        close(fd);
        return -1;
    }

    char output_path[300];
    snprintf(output_path, sizeof(output_path), "%s/%s", output_dir, header.filename);
    FILE *output_file = fopen(output_path, "wb");
    if (output_file == NULL) {
        perror("Failed to create output file");
        free(file_buffer);
        close(fd);
        return -1;
    }

    fwrite(file_buffer, 1, header.filesize, output_file);
    
    fclose(output_file);
    free(file_buffer);
    close(fd);
    return 0;
}

void list_recoverable_offsets(const char *disk_image) {
    int fd = open(disk_image, O_RDONLY);
    if (fd < 0) {
        perror("Failed to open disk image");
        return;
    }

    unsigned long offset = 0;
    while (1) {
        FileHeader header;
        lseek(fd, offset, SEEK_SET);
        if (read(fd, &header, sizeof(FileHeader)) < sizeof(FileHeader)) break;

        if (header.magic_number == MAGIC_NUMBER) {
            printf("Found recoverable file: %s at offset %lu with size %zu bytes\n", 
                   header.filename, offset, header.filesize);
            offset += sizeof(FileHeader) + header.filesize;
        } else {
            offset += BLOCK_SIZE;  // move to the next block
        }
    }

    close(fd);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <disk_image_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    create_recovery_directory();
    const char *disk_image = argv[1];

    list_recoverable_offsets(disk_image);

    char response;
    printf("Would you like to recover all found files? (y/n): ");
    response = getchar();
    
    if (response == 'y' || response == 'Y') {
        unsigned long offset = 0;
        while (1) {
            FileHeader header;
            lseek(open(disk_image, O_RDONLY), offset, SEEK_SET);
            if (read(open(disk_image, O_RDONLY), &header, sizeof(FileHeader)) < sizeof(FileHeader)) break;
            
            if (header.magic_number == MAGIC_NUMBER) {
                recover_file(disk_image, RECOVERY_DIR, offset);
            }
            offset += BLOCK_SIZE;  // assuming files are properly aligned
        }
        printf("All recoverable files have been processed.\n");
    } else {
        printf("No files were recovered.\n");
    }

    return EXIT_SUCCESS;
}