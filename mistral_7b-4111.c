//MISTRAL-7B DATASET v1.0 Category: File Backup System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

#define BACKUP_DIR "backup"
#define FILE_MAGIC 0xDEADBEEF

typedef struct file_metadata {
    char filename[256];
    off_t file_size;
    time_t last_modified;
    int magic;
} file_metadata;

void backup_file(const char *file_path) {
    int fd_src, fd_dst;
    off_t file_size;
    char *buffer;
    file_metadata src_metadata, dst_metadata;

    // Open source file for reading
    fd_src = open(file_path, O_RDONLY);
    if (fd_src == -1) {
        perror("Error opening source file");
        return;
    }

    // Get file metadata
    fstat(fd_src, &src_metadata);

    // Create destination directory if not exists
    mkdir(BACKUP_DIR, 0755);

    // Construct destination file path
    snprintf(dst_metadata.filename, sizeof(dst_metadata.filename), "%s/%s_%ld_%06ld.bak", BACKUP_DIR, file_path, (long) getpid(), (long) time(NULL));

    // Open destination file for writing
    fd_dst = open(dst_metadata.filename, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (fd_dst == -1) {
        perror("Error opening destination file");
        close(fd_src);
        return;
    }

    // Set file metadata for destination file
    dst_metadata.file_size = src_metadata.file_size;
    dst_metadata.last_modified = src_metadata.last_modified;
    dst_metadata.magic = FILE_MAGIC;
    write(fd_dst, &dst_metadata, sizeof(file_metadata));

    // Read source file into buffer
    file_size = src_metadata.file_size;
    buffer = malloc(file_size);
    if (buffer == NULL) {
        perror("Error allocating memory for buffer");
        close(fd_src);
        close(fd_dst);
        return;
    }

    // Read source file into buffer
    if (read(fd_src, buffer, file_size) != file_size) {
        perror("Error reading source file");
        free(buffer);
        close(fd_src);
        close(fd_dst);
        return;
    }

    // Write buffer to destination file
    if (write(fd_dst, buffer, file_size) != file_size) {
        perror("Error writing to destination file");
        free(buffer);
        close(fd_src);
        close(fd_dst);
        return;
    }

    // Free buffer and close files
    free(buffer);
    close(fd_src);
    close(fd_dst);

    printf("File '%s' backed up to '%s'\n", file_path, dst_metadata.filename);
}

int main(int argc, char *argv[]) {
    int i;

    // Check command line arguments
    if (argc < 2) {
        fprintf(stderr, "Usage: %s [file...]\n", argv[0]);
        return 1;
    }

    // Backup each file
    for (i = 1; i < argc; i++) {
        backup_file(argv[i]);
    }

    return 0;
}