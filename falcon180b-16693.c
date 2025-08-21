//Falcon-180B DATASET v1.0 Category: Image Editor ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <sys/wait.h>

#define HEIGHT 100
#define WIDTH 100

int maze[HEIGHT][WIDTH];
int player_x = 0, player_y = 0;
int player_dir = 0;
int player_speed = 10;

void init_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = rand() % 2;
        }
    }
}

void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 0) {
                printf(" ");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

void move_player(int dx, int dy) {
    if (dx == 0 && dy == 0) {
        return;
    }
    int new_x = player_x + dx;
    int new_y = player_y + dy;
    if (new_x >= 0 && new_x < HEIGHT && new_y >= 0 && new_y < WIDTH) {
        if (maze[new_x][new_y] == 0) {
            player_x = new_x;
            player_y = new_y;
        }
    }
}

void *player_thread(void *arg) {
    while (1) {
        usleep(player_speed * 1000);
        move_player(0, -1);
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    init_maze();
    print_maze();

    pthread_t thread_id;
    pthread_create(&thread_id, NULL, player_thread, NULL);

    while (1) {
        usleep(100000);
        system("clear");
        print_maze();
    }

    return 0;
}