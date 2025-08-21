//Code Llama-13B DATASET v1.0 Category: File Backup System ; Style: minimalist
/*
 * File Backup System
 *
 * A simple program that allows users to backup and restore files.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>

#define BUF_SIZE 1024

int backup_file(char *filepath, char *backup_path) {
    int fd = open(filepath, O_RDONLY);
    if (fd == -1) {
        perror("Error opening file");
        return 1;
    }

    int backup_fd = open(backup_path, O_WRONLY | O_CREAT | O_EXCL, 0644);
    if (backup_fd == -1) {
        perror("Error creating backup file");
        close(fd);
        return 1;
    }

    char buf[BUF_SIZE];
    ssize_t bytes_read;
    while ((bytes_read = read(fd, buf, BUF_SIZE)) > 0) {
        write(backup_fd, buf, bytes_read);
    }

    close(fd);
    close(backup_fd);

    return 0;
}

int restore_file(char *backup_path, char *filepath) {
    int backup_fd = open(backup_path, O_RDONLY);
    if (backup_fd == -1) {
        perror("Error opening backup file");
        return 1;
    }

    int fd = open(filepath, O_WRONLY | O_CREAT | O_EXCL, 0644);
    if (fd == -1) {
        perror("Error creating file");
        close(backup_fd);
        return 1;
    }

    char buf[BUF_SIZE];
    ssize_t bytes_read;
    while ((bytes_read = read(backup_fd, buf, BUF_SIZE)) > 0) {
        write(fd, buf, bytes_read);
    }

    close(backup_fd);
    close(fd);

    return 0;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <filepath> <backup_path>\n", argv[0]);
        return 1;
    }

    char *filepath = argv[1];
    char *backup_path = argv[2];

    if (backup_file(filepath, backup_path) != 0) {
        printf("Error backing up file\n");
        return 1;
    }

    if (restore_file(backup_path, filepath) != 0) {
        printf("Error restoring file\n");
        return 1;
    }

    printf("File backup and restore successful\n");

    return 0;
}