//Code Llama-13B DATASET v1.0 Category: File Backup System ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/wait.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <file/directory>\n", argv[0]);
        return 1;
    }

    char *file_path = argv[1];

    // Check if file exists
    if (access(file_path, F_OK) == -1) {
        printf("File not found: %s\n", file_path);
        return 1;
    }

    // Get file size
    struct stat st;
    if (stat(file_path, &st) == -1) {
        printf("Error getting file size: %s\n", file_path);
        return 1;
    }

    // Create backup file
    char backup_path[BUFFER_SIZE];
    sprintf(backup_path, "%s.bak", file_path);
    int backup_fd = open(backup_path, O_WRONLY | O_CREAT | O_TRUNC, 0666);
    if (backup_fd == -1) {
        printf("Error creating backup file: %s\n", backup_path);
        return 1;
    }

    // Copy file to backup file
    int src_fd = open(file_path, O_RDONLY);
    if (src_fd == -1) {
        printf("Error opening file: %s\n", file_path);
        close(backup_fd);
        return 1;
    }

    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;
    while ((bytes_read = read(src_fd, buffer, BUFFER_SIZE)) > 0) {
        if (write(backup_fd, buffer, bytes_read) != bytes_read) {
            printf("Error writing to backup file: %s\n", backup_path);
            close(src_fd);
            close(backup_fd);
            return 1;
        }
    }

    close(src_fd);
    close(backup_fd);

    // Update file timestamp
    struct timespec times[2];
    times[0].tv_sec = time(NULL);
    times[1].tv_sec = times[0].tv_sec;
    times[0].tv_nsec = UTIME_OMIT;
    times[1].tv_nsec = UTIME_OMIT;
    if (utimensat(0, file_path, times, 0) == -1) {
        printf("Error updating file timestamp: %s\n", file_path);
        return 1;
    }

    return 0;
}