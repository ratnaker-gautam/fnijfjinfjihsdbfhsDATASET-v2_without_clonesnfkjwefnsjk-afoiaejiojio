//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/stat.h>

#define BUF_SIZE 4096

typedef struct {
    char *filename;
    int fd;
    int mode;
} file_t;

void *encrypt_thread(void *arg) {
    file_t *file = (file_t *) arg;
    char buffer[BUF_SIZE];
    char *encrypted_buffer = malloc(BUF_SIZE);
    int bytes_read;
    int bytes_written;

    while ((bytes_read = read(file->fd, buffer, BUF_SIZE)) > 0) {
        for (int i = 0; i < bytes_read; i++) {
            encrypted_buffer[i] = buffer[i] ^ 0xAA;
        }
        write(file->fd, encrypted_buffer, bytes_read);
    }

    free(encrypted_buffer);
    close(file->fd);
    return NULL;
}

int main() {
    char *filename;
    char *output_filename;
    int mode;
    int fd;
    file_t *file;

    printf("Enter filename to encrypt: ");
    scanf("%s", filename);

    printf("Enter output filename: ");
    scanf("%s", output_filename);

    printf("Enter mode (0=read, 1=write): ");
    scanf("%d", &mode);

    fd = open(filename, mode);
    if (fd == -1) {
        printf("Error opening file: %s\n", strerror(errno));
        return 1;
    }

    file = malloc(sizeof(file_t));
    file->filename = filename;
    file->fd = fd;
    file->mode = mode;

    pthread_t thread_id;
    pthread_create(&thread_id, NULL, encrypt_thread, file);

    pthread_join(thread_id, NULL);

    close(fd);
    free(file);

    return 0;
}