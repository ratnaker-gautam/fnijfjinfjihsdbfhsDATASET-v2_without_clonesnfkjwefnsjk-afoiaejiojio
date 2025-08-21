//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_THREADS 4

typedef struct {
    char *src_path;
    char *dst_path;
    int src_fd;
    int dst_fd;
    size_t src_size;
    size_t dst_size;
} file_info;

void *backup_thread(void *arg) {
    file_info *info = (file_info *)arg;

    // Read the source file
    char *src_buf = malloc(info->src_size);
    if (src_buf == NULL) {
        perror("malloc");
        return NULL;
    }
    int nbytes = read(info->src_fd, src_buf, info->src_size);
    if (nbytes < 0) {
        perror("read");
        free(src_buf);
        return NULL;
    }

    // Write the destination file
    nbytes = write(info->dst_fd, src_buf, info->src_size);
    if (nbytes < 0) {
        perror("write");
        free(src_buf);
        return NULL;
    }

    // Free the memory
    free(src_buf);

    return NULL;
}

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s src_path dst_path\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Get the source and destination file paths
    char *src_path = argv[1];
    char *dst_path = argv[2];

    // Get the source file size
    struct stat src_stat;
    if (stat(src_path, &src_stat) < 0) {
        perror("stat");
        return EXIT_FAILURE;
    }
    size_t src_size = src_stat.st_size;

    // Create the destination file
    int dst_fd = open(dst_path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (dst_fd < 0) {
        perror("open");
        return EXIT_FAILURE;
    }

    // Allocate memory for the file info
    file_info *info = malloc(sizeof(file_info));
    if (info == NULL) {
        perror("malloc");
        return EXIT_FAILURE;
    }

    // Initialize the file info
    info->src_path = src_path;
    info->dst_path = dst_path;
    info->src_fd = open(src_path, O_RDONLY);
    info->dst_fd = dst_fd;
    info->src_size = src_size;
    info->dst_size = src_size;

    // Create the backup thread
    pthread_t tid;
    if (pthread_create(&tid, NULL, backup_thread, info) != 0) {
        perror("pthread_create");
        return EXIT_FAILURE;
    }

    // Wait for the backup thread to finish
    if (pthread_join(tid, NULL) != 0) {
        perror("pthread_join");
        return EXIT_FAILURE;
    }

    // Free the memory
    free(info);

    return EXIT_SUCCESS;
}