//GEMINI-pro DATASET v1.0 Category: File Synchronizer ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <dirent.h>
#include <string.h>

#define BUF_SIZE 4096

void print_usage() {
    printf("Usage: filesync <source dir> <destination dir>\n");
}

int main(int argc, char **argv) {
    if (argc != 3) {
        print_usage();
        return 1;
    }

    char *src_dir = argv[1];
    char *dst_dir = argv[2];

    struct stat src_stat;
    if (stat(src_dir, &src_stat) == -1) {
        perror("stat");
        return 1;
    }

    if (!S_ISDIR(src_stat.st_mode)) {
        fprintf(stderr, "%s is not a directory\n", src_dir);
        return 1;
    }

    struct stat dst_stat;
    if (stat(dst_dir, &dst_stat) == -1) {
        mkdir(dst_dir, 0755);
        dst_stat.st_mode = S_IFDIR | 0755;
    }

    if (!S_ISDIR(dst_stat.st_mode)) {
        fprintf(stderr, "%s is not a directory\n", dst_dir);
        return 1;
    }

    DIR *src_dirp = opendir(src_dir);
    if (src_dirp == NULL) {
        perror("opendir");
        return 1;
    }

    DIR *dst_dirp = opendir(dst_dir);
    if (dst_dirp == NULL) {
        perror("opendir");
        return 1;
    }

    struct dirent *src_dirent;
    struct dirent *dst_dirent;

    while ((src_dirent = readdir(src_dirp)) != NULL) {
        if (strcmp(src_dirent->d_name, ".") == 0 || strcmp(src_dirent->d_name, "..") == 0) {
            continue;
        }

        char src_path[PATH_MAX];
        snprintf(src_path, sizeof(src_path), "%s/%s", src_dir, src_dirent->d_name);

        char dst_path[PATH_MAX];
        snprintf(dst_path, sizeof(dst_path), "%s/%s", dst_dir, src_dirent->d_name);

        struct stat src_file_stat;
        if (stat(src_path, &src_file_stat) == -1) {
            perror("stat");
            continue;
        }

        struct stat dst_file_stat;
        if (stat(dst_path, &dst_file_stat) == -1) {
            // File does not exist in destination directory, create it
            int fd = open(dst_path, O_CREAT | O_WRONLY, src_file_stat.st_mode);
            if (fd == -1) {
                perror("open");
                continue;
            }
            close(fd);
            dst_file_stat.st_mode = src_file_stat.st_mode;
            dst_file_stat.st_size = 0;
        }

        if (src_file_stat.st_mtime > dst_file_stat.st_mtime) {
            // File in source directory is newer, copy it to destination directory
            int src_fd = open(src_path, O_RDONLY);
            if (src_fd == -1) {
                perror("open");
                continue;
            }

            int dst_fd = open(dst_path, O_WRONLY | O_TRUNC);
            if (dst_fd == -1) {
                perror("open");
                close(src_fd);
                continue;
            }

            char buf[BUF_SIZE];
            ssize_t bytes_read;
            while ((bytes_read = read(src_fd, buf, sizeof(buf))) > 0) {
                if (write(dst_fd, buf, bytes_read) != bytes_read) {
                    perror("write");
                    close(src_fd);
                    close(dst_fd);
                    break;
                }
            }

            if (bytes_read == -1) {
                perror("read");
                close(src_fd);
                close(dst_fd);
            }

            close(src_fd);
            close(dst_fd);
        }
    }

    closedir(src_dirp);
    closedir(dst_dirp);

    return 0;
}