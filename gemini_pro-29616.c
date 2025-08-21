//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <math.h>

#define CHUNK 1024  /* Chunk size for reading and writing waveforms. */

static int fd = -1;
static int running = 1;

static void sigint(int signum) {
    if (fd >= 0) close(fd);
    running = 0;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    signal(SIGINT, sigint);

    while (running) {
        short buf[CHUNK];

        int n = read(fd, buf, sizeof(buf));
        if (n <= 0) {
            if (n == 0) fprintf(stderr, "EOF\n");
            else perror("read");
            break;
        }

        for (int i = 0; i < n; i++) {
            float x = (float)buf[i] / 32768;
            float y = sin(x * 2 * M_PI * 440);
            buf[i] = (short)(y * 32768);
        }

        write(1, buf, n);
    }

    close(fd);
    return 0;
}