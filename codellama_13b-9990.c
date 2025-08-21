//Code Llama-13B DATASET v1.0 Category: File Synchronizer ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <dirent.h>
#include <errno.h>

#define MAX_PATH_LENGTH 1024

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <src_dir> <dst_dir>\n", argv[0]);
        return 1;
    }

    char src_path[MAX_PATH_LENGTH];
    char dst_path[MAX_PATH_LENGTH];

    strcpy(src_path, argv[1]);
    strcpy(dst_path, argv[2]);

    if (src_path[strlen(src_path) - 1] != '/') {
        strcat(src_path, "/");
    }

    if (dst_path[strlen(dst_path) - 1] != '/') {
        strcat(dst_path, "/");
    }

    DIR *src_dir = opendir(src_path);
    DIR *dst_dir = opendir(dst_path);

    if (src_dir == NULL) {
        fprintf(stderr, "Error: could not open source directory %s\n", src_path);
        return 1;
    }

    if (dst_dir == NULL) {
        fprintf(stderr, "Error: could not open destination directory %s\n", dst_path);
        return 1;
    }

    struct dirent *src_entry;
    struct dirent *dst_entry;

    while ((src_entry = readdir(src_dir)) != NULL) {
        if (strcmp(src_entry->d_name, ".") == 0 || strcmp(src_entry->d_name, "..") == 0) {
            continue;
        }

        char src_file[MAX_PATH_LENGTH];
        strcpy(src_file, src_path);
        strcat(src_file, src_entry->d_name);

        if (src_entry->d_type == DT_DIR) {
            char dst_dir[MAX_PATH_LENGTH];
            strcpy(dst_dir, dst_path);
            strcat(dst_dir, src_entry->d_name);

            mkdir(dst_dir, 0755);

            // Recursively sync subdirectories
            sync_dir(src_file, dst_dir);
        } else {
            // Copy file to destination directory
            char dst_file[MAX_PATH_LENGTH];
            strcpy(dst_file, dst_path);
            strcat(dst_file, src_entry->d_name);

            int src_fd = open(src_file, O_RDONLY);
            int dst_fd = open(dst_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);

            if (src_fd < 0 || dst_fd < 0) {
                fprintf(stderr, "Error: could not open file %s\n", src_file);
                continue;
            }

            char buf[4096];
            ssize_t bytes_read;
            while ((bytes_read = read(src_fd, buf, sizeof(buf))) > 0) {
                write(dst_fd, buf, bytes_read);
            }

            close(src_fd);
            close(dst_fd);
        }
    }

    closedir(src_dir);
    closedir(dst_dir);

    return 0;
}

void sync_dir(const char *src_dir, const char *dst_dir) {
    // TODO: Implement directory synchronization
}