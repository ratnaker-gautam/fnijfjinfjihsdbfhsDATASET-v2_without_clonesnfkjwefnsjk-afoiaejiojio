//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define BLOCK_SIZE 512
#define SEARCH_SIZE 1024
#define FILENAME_MAX_LEN 256
#define MAGIC_HEADER "RECOVERY"

typedef struct {
    char filename[FILENAME_MAX_LEN];
    size_t size;
    off_t offset;
} FileInfo;

// Function prototypes
void recover_file(int disk_fd, FileInfo* file_info, const char* output_dir);
void search_for_deleted_files(int disk_fd);
void log_recovery_info(FileInfo* file_info);

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <disk_image> <output_directory>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *disk_image = argv[1];
    const char *output_directory = argv[2];

    int disk_fd = open(disk_image, O_RDONLY);
    if (disk_fd < 0) {
        perror("Error opening disk image");
        return EXIT_FAILURE;
    }

    printf("Searching for deleted files in: %s\n", disk_image);
    search_for_deleted_files(disk_fd);

    close(disk_fd);
    return EXIT_SUCCESS;
}

void search_for_deleted_files(int disk_fd) {
    char buffer[SEARCH_SIZE];
    off_t offset = 0;
    ssize_t bytes_read;

    while ((bytes_read = pread(disk_fd, buffer, SEARCH_SIZE, offset)) > 0) {
        for (size_t i = 0; i < bytes_read - sizeof(MAGIC_HEADER); i++) {
            if (strncmp(&buffer[i], MAGIC_HEADER, sizeof(MAGIC_HEADER) - 1) == 0) {
                FileInfo file_info;
                memcpy(file_info.filename, &buffer[i + sizeof(MAGIC_HEADER) - 1], FILENAME_MAX_LEN);
                file_info.size = *(size_t*)&buffer[i + sizeof(MAGIC_HEADER) - 1 + FILENAME_MAX_LEN];
                file_info.offset = offset + i;

                // Recover the file
                recover_file(disk_fd, &file_info, "recovered_files");
                log_recovery_info(&file_info);
            }
        }
        offset += bytes_read;
    }
}

void recover_file(int disk_fd, FileInfo* file_info, const char* output_dir) {
    char output_file_path[FILENAME_MAX_LEN];
    snprintf(output_file_path, sizeof(output_file_path), "%s/%s", output_dir, file_info->filename);

    int output_fd = open(output_file_path, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR);
    if (output_fd < 0) {
        perror("Error creating output file");
        return;
    }

    char *file_buffer = malloc(file_info->size);
    if (file_buffer == NULL) {
        perror("Error allocating memory");
        close(output_fd);
        return;
    }

    pread(disk_fd, file_buffer, file_info->size, file_info->offset);
    write(output_fd, file_buffer, file_info->size);

    free(file_buffer);
    close(output_fd);
    printf("Recovered file: %s\n", output_file_path);
}

void log_recovery_info(FileInfo* file_info) {
    FILE *log_file = fopen("recovery_log.txt", "a");
    if (log_file == NULL) {
        perror("Error opening log file");
        return;
    }

    fprintf(log_file, "Recovered file: %s, Size: %zu bytes, Offset: %ld\n",
            file_info->filename, file_info->size, file_info->offset);
    
    fclose(log_file);
}