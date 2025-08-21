//Falcon2-11B DATASET v1.0 Category: Pac-Man Game Clone ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

#define WIDTH 10
#define HEIGHT 10

typedef struct {
    int x, y, dx, dy;
} point_t;

typedef struct {
    point_t pacman;
    point_t ghost;
} state_t;

static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
static int active = 0;

void update_pacman(state_t *s) {
    pthread_mutex_lock(&mutex);
    if (active) {
        s->pacman.x += s->pacman.dx;
        s->pacman.y += s->pacman.dy;
        if (s->pacman.x < 0 || s->pacman.x >= WIDTH || s->pacman.y < 0 || s->pacman.y >= HEIGHT) {
            s->pacman.dx = -s->pacman.dx;
            s->pacman.dy = -s->pacman.dy;
        }
    }
    pthread_mutex_unlock(&mutex);
}

void update_ghost(state_t *s) {
    pthread_mutex_lock(&mutex);
    if (active) {
        s->ghost.x += s->ghost.dx;
        s->ghost.y += s->ghost.dy;
        if (s->ghost.x < 0 || s->ghost.x >= WIDTH || s->ghost.y < 0 || s->ghost.y >= HEIGHT) {
            s->ghost.dx = -s->ghost.dx;
            s->ghost.dy = -s->ghost.dy;
        }
    }
    pthread_mutex_unlock(&mutex);
}

void update(state_t *s) {
    pthread_mutex_lock(&mutex);
    if (active) {
        if (s->pacman.x == s->ghost.x && s->pacman.y == s->ghost.y) {
            active = 0;
        }
        update_pacman(s);
        update_ghost(s);
    }
    pthread_mutex_unlock(&mutex);
}

int main() {
    state_t s;
    s.pacman.x = WIDTH / 2;
    s.pacman.y = HEIGHT / 2;
    s.ghost.x = WIDTH / 2;
    s.ghost.y = HEIGHT / 2;
    s.pacman.dx = 1;
    s.pacman.dy = 1;
    s.ghost.dx = 1;
    s.ghost.dy = 1;
    pthread_t pacman_thread, ghost_thread;
    pthread_create(&pacman_thread, NULL, update, (void *)&s.pacman);
    pthread_create(&ghost_thread, NULL, update, (void *)&s.ghost);
    pthread_join(pacman_thread, NULL);
    pthread_join(ghost_thread, NULL);
    return 0;
}