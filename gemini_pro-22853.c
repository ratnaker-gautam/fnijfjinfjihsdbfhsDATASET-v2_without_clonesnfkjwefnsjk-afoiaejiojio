//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>

#define UP 'w'
#define DOWN 's'
#define LEFT 'a'
#define RIGHT 'd'
#define LAND 'l'
#define TAKEOFF 't'
#define QUIT 'q'

struct drone {
    int fd;
    pthread_t tid;
    pthread_mutex_t lock;
};

struct drone *drone_init(const char *path) {
    struct drone *d = malloc(sizeof(struct drone));
    if (!d) return NULL;

    d->fd = open(path, O_RDWR | O_NOCTTY);
    if (d->fd < 0) {
        free(d);
        return NULL;
    }

    pthread_mutex_init(&d->lock, NULL);

    return d;
}

void drone_destroy(struct drone *d) {
    if (!d) return;

    pthread_cancel(d->tid);
    pthread_join(d->tid, NULL);
    pthread_mutex_destroy(&d->lock);
    close(d->fd);
    free(d);
}

void *drone_thread(void *arg) {
    struct drone *d = arg;
    char buf[1];

    while (1) {
        pthread_mutex_lock(&d->lock);
        if (read(d->fd, buf, 1) > 0) {
            switch (buf[0]) {
                case UP:
                    printf("UP\n");
                    break;
                case DOWN:
                    printf("DOWN\n");
                    break;
                case LEFT:
                    printf("LEFT\n");
                    break;
                case RIGHT:
                    printf("RIGHT\n");
                    break;
                case LAND:
                    printf("LAND\n");
                    break;
                case TAKEOFF:
                    printf("TAKEOFF\n");
                    break;
                case QUIT:
                    pthread_mutex_unlock(&d->lock);
                    return NULL;
            }
        }
        pthread_mutex_unlock(&d->lock);
    }

    return NULL;
}

int main(void) {
    struct drone *d = drone_init("/dev/ttyUSB0");
    if (!d) {
        perror("drone_init");
        return EXIT_FAILURE;
    }

    pthread_create(&d->tid, NULL, drone_thread, d);

    while (1) {
        char c = getchar();
        if (c == QUIT) break;

        pthread_mutex_lock(&d->lock);
        write(d->fd, &c, 1);
        pthread_mutex_unlock(&d->lock);
    }

    drone_destroy(d);

    return EXIT_SUCCESS;
}