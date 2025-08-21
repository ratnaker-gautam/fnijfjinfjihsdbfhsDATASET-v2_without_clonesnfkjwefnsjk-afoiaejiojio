//GEMINI-pro DATASET v1.0 Category: Antivirus scanner ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include <poll.h>
#include <signal.h>

#define BUFFER_SIZE 4096

static int running = 1;

void signal_handler(int signo)
{
    running = 0;
}

int main(int argc, char **argv)
{
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd < 0) {
        perror("open()");
        return EXIT_FAILURE;
    }

    struct stat st;
    if (fstat(fd, &st) < 0) {
        perror("fstat()");
        close(fd);
        return EXIT_FAILURE;
    }

    void *p = mmap(NULL, st.st_size, PROT_READ, MAP_PRIVATE, fd, 0);
    if (p == MAP_FAILED) {
        perror("mmap()");
        close(fd);
        return EXIT_FAILURE;
    }

    close(fd);

    struct pollfd pfd = { .fd = fd, .events = POLLIN };

    signal(SIGINT, signal_handler);

    while (running) {
        int n = poll(&pfd, 1, -1);
        if (n < 0) {
            perror("poll()");
            break;
        }

        if (pfd.revents & POLLIN) {
            char buffer[BUFFER_SIZE];
            int n = read(fd, buffer, BUFFER_SIZE);
            if (n < 0) {
                perror("read()");
                break;
            }

            // Scan the buffer for viruses

            // ...

            if (n == 0) {
                break;
            }
        }
    }

    munmap(p, st.st_size);

    return EXIT_SUCCESS;
}