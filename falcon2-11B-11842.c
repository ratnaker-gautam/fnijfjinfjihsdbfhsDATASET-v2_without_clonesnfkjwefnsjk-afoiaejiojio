//Falcon2-11B DATASET v1.0 Category: Breakout Game Clone ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define PI 3.14159265358979323846
#define FPS 60
#define TILESIZE 32
#define TILECOUNT 20
#define GRIDWIDTH (TILECOUNT * TILESIZE)
#define GRIDHEIGHT (TILECOUNT * TILESIZE)

typedef struct {
    int x, y, dx, dy, radius;
} Ball;

typedef struct {
    int x, y;
} Brick;

Ball balls[4];
Brick bricks[4][4];

int brick_index(int x, int y) {
    return y * 4 + x;
}

void spawn_ball(Ball *ball) {
    ball->x = (rand() % GRIDWIDTH) - GRIDWIDTH / 2;
    ball->y = (rand() % GRIDHEIGHT) - GRIDHEIGHT / 2;
    ball->dx = (rand() % 2)? 1 : -1;
    ball->dy = (rand() % 2)? 1 : -1;
    ball->radius = rand() % 10 + 1;
}

void move_balls(void) {
    for (int i = 0; i < 4; i++) {
        balls[i].x += balls[i].dx;
        balls[i].y += balls[i].dy;
        if (balls[i].x < 0 || balls[i].x >= GRIDWIDTH || balls[i].y < 0 || balls[i].y >= GRIDHEIGHT) {
            balls[i].dx = -balls[i].dx;
            balls[i].dy = -balls[i].dy;
        }
    }
}

void update_bricks(void) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            bricks[i][j].x += (rand() % 2)? 1 : -1;
            bricks[i][j].y += (rand() % 2)? 1 : -1;
            if (bricks[i][j].x < 0 || bricks[i][j].x >= GRIDWIDTH || bricks[i][j].y < 0 || bricks[i][j].y >= GRIDHEIGHT) {
                bricks[i][j].x = (rand() % GRIDWIDTH) - GRIDWIDTH / 2;
                bricks[i][j].y = (rand() % GRIDHEIGHT) - GRIDHEIGHT / 2;
            }
        }
    }
}

void draw_grid(void) {
    printf("+-------+-------+-------+\n");
    for (int i = 0; i < GRIDWIDTH; i++) {
        printf("|");
        for (int j = 0; j < GRIDHEIGHT; j++) {
            printf("%c", j % 2 == 0? '.' : '|');
        }
        printf("|\n");
    }
    printf("+-------+-------+-------+\n");
}

void draw_bricks(void) {
    printf("+-------+-------+-------+\n");
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            printf("%d ", brick_index(j, i));
        }
        printf("\n");
    }
    printf("+-------+-------+-------+\n");
}

void draw_balls(void) {
    for (int i = 0; i < 4; i++) {
        printf("%d ", balls[i].x);
        printf("%d ", balls[i].y);
        printf("%.1f ", balls[i].radius);
        printf("\n");
    }
}

void draw_game(void) {
    draw_grid();
    draw_bricks();
    draw_balls();
    printf("FPS: %.1f\n", 1.0 / (double) clock() / (double) CLOCKS_PER_SEC);
    fflush(stdout);
}

void *worker(void *arg) {
    int *ball_index = (int *) arg;
    Ball *ball = &balls[*ball_index];
    for (int i = 0; i < 1000000; i++) {
        ball->x += 0.001 * ball->dx;
        ball->y += 0.001 * ball->dy;
        if (ball->x < 0 || ball->x >= GRIDWIDTH || ball->y < 0 || ball->y >= GRIDHEIGHT) {
            ball->dx = -ball->dx;
            ball->dy = -ball->dy;
        }
    }
    return NULL;
}

int main(void) {
    pthread_t worker_threads[4];
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_JOINABLE);

    for (int i = 0; i < 4; i++) {
        spawn_ball(&balls[i]);
        pthread_create(&worker_threads[i], &attr, worker, (void *) &i);
    }

    for (int i = 0; i < 4; i++) {
        pthread_join(worker_threads[i], NULL);
    }

    while (1) {
        move_balls();
        update_bricks();
        draw_game();
        usleep(1000000 / FPS);
    }
    return 0;
}