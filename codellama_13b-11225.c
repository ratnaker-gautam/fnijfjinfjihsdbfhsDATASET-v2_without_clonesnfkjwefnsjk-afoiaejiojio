//Code Llama-13B DATASET v1.0 Category: File Backup System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <time.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>

#define BUF_SIZE 4096

void create_backup_dir(char *backup_dir) {
    if (mkdir(backup_dir, 0755) != 0) {
        perror("mkdir");
        exit(EXIT_FAILURE);
    }
}

void backup_file(char *file_path, char *backup_dir) {
    char backup_file_path[BUF_SIZE];
    int file_fd;
    int backup_file_fd;
    char buf[BUF_SIZE];
    ssize_t nread;
    struct stat file_stat;

    file_fd = open(file_path, O_RDONLY);
    if (file_fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    if (fstat(file_fd, &file_stat) == -1) {
        perror("fstat");
        exit(EXIT_FAILURE);
    }

    snprintf(backup_file_path, BUF_SIZE, "%s/%s.%ld", backup_dir, file_path, (long)time(NULL));

    backup_file_fd = open(backup_file_path, O_CREAT | O_WRONLY, file_stat.st_mode);
    if (backup_file_fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    while ((nread = read(file_fd, buf, BUF_SIZE)) > 0) {
        write(backup_file_fd, buf, nread);
    }

    close(file_fd);
    close(backup_file_fd);
}

int main(int argc, char *argv[]) {
    char backup_dir[BUF_SIZE];
    char file_path[BUF_SIZE];
    int i;

    if (argc < 3) {
        printf("Usage: %s <backup_dir> <file1> <file2> ... <fileN>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    create_backup_dir(argv[1]);

    for (i = 2; i < argc; i++) {
        backup_file(argv[i], argv[1]);
    }

    return EXIT_SUCCESS;
}