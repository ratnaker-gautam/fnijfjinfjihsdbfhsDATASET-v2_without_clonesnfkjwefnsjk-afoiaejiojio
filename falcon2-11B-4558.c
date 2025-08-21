//Falcon2-11B DATASET v1.0 Category: System boot optimizer ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <dirent.h>
#include <sys/wait.h>
#include <time.h>
#include <pthread.h>

#define NTHREADS 2

void* thread_func(void* args) {
    char* path = (char*) args;
    int fd = open(path, O_RDONLY);
    if (fd < 0) {
        perror("open");
        return NULL;
    }

    char buffer[4096];
    int n = 0;
    while (1) {
        n = read(fd, buffer, sizeof(buffer));
        if (n < 0) {
            perror("read");
            close(fd);
            return NULL;
        }
        if (n == 0) {
            close(fd);
            break;
        }
        buffer[n] = 0;
        printf("%s", buffer);
    }
    close(fd);
}

int main() {
    int fd;
    char* path = "test.txt";
    if ((fd = open(path, O_RDONLY)) < 0) {
        perror("open");
        return 1;
    }

    char buffer[4096];
    int n = 0;
    while (1) {
        n = read(fd, buffer, sizeof(buffer));
        if (n < 0) {
            perror("read");
            close(fd);
            return 1;
        }
        if (n == 0) {
            close(fd);
            break;
        }
        buffer[n] = 0;
        printf("%s", buffer);
    }
    close(fd);

    return 0;
}