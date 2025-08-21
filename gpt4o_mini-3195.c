//GPT-4o-mini DATASET v1.0 Category: Data recovery tool ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define BLOCK_SIZE 512
#define MAX_BLOCKS 1024
#define MAX_RECOVERY_FILES 100

typedef struct {
    char filename[256];
    char file_data[BLOCK_SIZE * MAX_BLOCKS];
    int blocks_used;
} RecoveredFile;

void print_usage() {
    printf("Usage: ./data_recovery_tool <device_file>\n");
    printf("Example: ./data_recovery_tool /dev/sdX\n");
}

int open_device(const char *device_file) {
    int fd = open(device_file, O_RDONLY);
    if (fd == -1) {
        perror("Error opening device file");
        exit(EXIT_FAILURE);
    }
    return fd;
}

void read_block(int fd, off_t block_num, char *buffer) {
    if (lseek(fd, block_num * BLOCK_SIZE, SEEK_SET) == -1) {
        perror("Error seeking to block");
        exit(EXIT_FAILURE);
    }
    
    if (read(fd, buffer, BLOCK_SIZE) != BLOCK_SIZE) {
        perror("Error reading block");
        exit(EXIT_FAILURE);
    }
}

int is_valid_file_header(char *buffer) {
    // Here you would implement a real file header check
    // For demonstration, we'll assume files start with "FILE:"
    return strncmp(buffer, "FILE:", 5) == 0;
}

void recover_file(char *buffer, RecoveredFile *file) {
    sscanf(buffer, "%255s %d", file->filename, &file->blocks_used);
    memcpy(file->file_data, buffer + 6, BLOCK_SIZE * file->blocks_used);
}

void save_recovered_file(RecoveredFile *file) {
    FILE *output_file = fopen(file->filename, "wb");
    if (output_file) {
        fwrite(file->file_data, BLOCK_SIZE, file->blocks_used, output_file);
        fclose(output_file);
        printf("Recovered file: %s with %d blocks\n", file->filename, file->blocks_used);
    } else {
        perror("Error saving recovered file");
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_usage();
        return EXIT_FAILURE;
    }

    int fd = open_device(argv[1]);
    char buffer[BLOCK_SIZE];
    RecoveredFile recovered_files[MAX_RECOVERY_FILES];
    int file_count = 0;

    for (off_t block_num = 0; block_num < MAX_BLOCKS; block_num++) {
        read_block(fd, block_num, buffer);
        
        if (is_valid_file_header(buffer)) {
            if (file_count < MAX_RECOVERY_FILES) {
                recover_file(buffer, &recovered_files[file_count]);
                file_count++;
            } else {
                printf("Maximum file recovery limit reached!\n");
                break;
            }
        }
    }

    for (int i = 0; i < file_count; i++) {
        save_recovered_file(&recovered_files[i]);
    }

    close(fd);
    return EXIT_SUCCESS;
}