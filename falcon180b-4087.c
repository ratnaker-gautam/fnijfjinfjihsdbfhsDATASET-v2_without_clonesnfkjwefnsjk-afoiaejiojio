//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/stat.h>
#include <fcntl.h>

#define BUFFER_SIZE 10240

struct file_info {
    char *path;
    int fd;
    struct stat st;
};

int compare_files(const void *a, const void *b) {
    const struct file_info *file_a = (const struct file_info *)a;
    const struct file_info *file_b = (const struct file_info *)b;

    if (file_a->st.st_size!= file_b->st.st_size) {
        return 1;
    }

    if (memcmp(file_a->path, file_b->path, strlen(file_a->path))!= 0) {
        return 1;
    }

    return 0;
}

int sync_files(int num_files, struct file_info files[]) {
    qsort(files, num_files, sizeof(struct file_info), compare_files);

    for (int i = 0; i < num_files - 1; i++) {
        int src_fd = files[i].fd;
        int dest_fd = files[i + 1].fd;

        char buffer[BUFFER_SIZE];
        int bytes_read = 0;

        while ((bytes_read = read(src_fd, buffer, BUFFER_SIZE)) > 0) {
            write(dest_fd, buffer, bytes_read);
        }

        if (bytes_read == -1) {
            perror("read");
            return 1;
        }
    }

    return 0;
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s source_file destination_file [source_file2 destination_file2...]\n", argv[0]);
        return 1;
    }

    int num_files = argc - 2;
    struct file_info files[num_files];

    for (int i = 0; i < num_files; i++) {
        files[i].path = argv[i + 2];
        files[i].fd = open(files[i].path, O_RDONLY);

        if (files[i].fd == -1) {
            perror("open");
            return 1;
        }

        if (fstat(files[i].fd, &files[i].st) == -1) {
            perror("fstat");
            return 1;
        }
    }

    sync_files(num_files, files);

    for (int i = 0; i < num_files; i++) {
        close(files[i].fd);
    }

    return 0;
}