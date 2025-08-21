//GPT-4o-mini DATASET v1.0 Category: File Synchronizer ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/inotify.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/stat.h>
#include <fcntl.h>

#define EVENT_SIZE  ( sizeof (struct inotify_event) )
#define BUF_LEN     ( 1024 * ( EVENT_SIZE + 16 ) )
#define MAX_PATH_LEN 1024

void copy_file(const char *src, const char *dest) {
    FILE *source = fopen(src, "rb");
    if (!source) {
        perror("Source file open error");
        return;
    }

    FILE *destination = fopen(dest, "wb");
    if (!destination) {
        fclose(source);
        perror("Destination file open error");
        return;
    }

    char buffer[BUFSIZ];
    size_t bytes;
    while ((bytes = fread(buffer, 1, sizeof(buffer), source)) > 0) {
        fwrite(buffer, 1, bytes, destination);
    }

    fclose(source);
    fclose(destination);
}

void sync_file(const char *src_dir, const char *dest_dir, const char *file_name) {
    char src_path[MAX_PATH_LEN];
    char dest_path[MAX_PATH_LEN];

    snprintf(src_path, sizeof(src_path), "%s/%s", src_dir, file_name);
    snprintf(dest_path, sizeof(dest_path), "%s/%s", dest_dir, file_name);

    struct stat file_info;
    if (stat(src_path, &file_info) == -1) {
        perror("Stat error");
        return;
    }

    struct stat dest_info;
    // Check if the destination file exists
    if (stat(dest_path, &dest_info) == 0) {
        // If it exists, compare modification times
        if (file_info.st_mtime <= dest_info.st_mtime) {
            printf("Destination is up to date for: %s\n", file_name);
            return; // No need to copy
        }
    }

    printf("Copying: %s to %s\n", src_path, dest_path);
    copy_file(src_path, dest_path);
}

void monitor_directory(const char *src_dir, const char *dest_dir) {
    int fd = inotify_init();
    if (fd < 0) {
        perror("inotify_init");
        exit(EXIT_FAILURE);
    }

    int wd = inotify_add_watch(fd, src_dir, IN_CREATE | IN_MODIFY | IN_DELETE);
    if (wd == -1) {
        perror("inotify_add_watch");
        exit(EXIT_FAILURE);
    }

    char buffer[BUF_LEN];

    while (1) {
        int length = read(fd, buffer, BUF_LEN);
        if (length < 0) {
            perror("read");
            break;
        }

        for (int i = 0; i < length;) {
            struct inotify_event *event = (struct inotify_event *)&buffer[i];

            if (event->len) {
                if (event->mask & IN_CREATE || event->mask & IN_MODIFY) {
                    sync_file(src_dir, dest_dir, event->name);
                } else if (event->mask & IN_DELETE) {
                    char dest_path[MAX_PATH_LEN];
                    snprintf(dest_path, sizeof(dest_path), "%s/%s", dest_dir, event->name);
                    if (remove(dest_path) == 0) {
                        printf("Deleted: %s\n", dest_path);
                    } else {
                        perror("Deletion error");
                    }
                }
            }
            i += EVENT_SIZE + event->len;
        }
    }

    inotify_rm_watch(fd, wd);
    close(fd);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <source_directory> <destination_directory>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *src_dir = argv[1];
    const char *dest_dir = argv[2];

    DIR *dir = opendir(src_dir);
    if (!dir) {
        perror("Source directory open error");
        return EXIT_FAILURE;
    }
    closedir(dir);

    dir = opendir(dest_dir);
    if (!dir) {
        perror("Destination directory open error");
        return EXIT_FAILURE;
    }
    closedir(dir);

    printf("Monitoring changes in %s and syncing to %s\n", src_dir, dest_dir);
    monitor_directory(src_dir, dest_dir);

    return EXIT_SUCCESS;
}