//GEMINI-pro DATASET v1.0 Category: File Synchronizer ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <semaphore.h>

int main(int argc, char *argv[]) {
    if (argc != 4) {
        printf("Usage: %s <source file> <destination file> <semaphore name>\n", argv[0]);
        return 1;
    }

    int source_fd = open(argv[1], O_RDONLY);
    if (source_fd == -1) {
        perror("open source file");
        return 1;
    }

    int destination_fd = open(argv[2], O_WRONLY | O_TRUNC | O_CREAT, 0644);
    if (destination_fd == -1) {
        perror("open destination file");
        return 1;
    }

    sem_t *sem = sem_open(argv[3], O_CREAT | O_EXCL, 0644, 0);
    if (sem == SEM_FAILED) {
        perror("sem_open");
        return 1;
    }

    char buffer[1024];
    while (1) {
        sem_wait(sem);

        int bytes_read = read(source_fd, buffer, sizeof(buffer));
        if (bytes_read == 0) break;

        write(destination_fd, buffer, bytes_read);

        sem_post(sem);
    }

    close(source_fd);
    close(destination_fd);
    sem_unlink(argv[3]);

    return 0;
}