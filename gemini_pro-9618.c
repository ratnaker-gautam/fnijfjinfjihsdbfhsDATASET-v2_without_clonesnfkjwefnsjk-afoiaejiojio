//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define WIDTH 80
#define HEIGHT 25

char map[HEIGHT][WIDTH];
int player_x, player_y;

pthread_mutex_t map_mutex = PTHREAD_MUTEX_INITIALIZER;

void generate_map() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (rand() % 10 == 0) {
                map[i][j] = '#';
            } else {
                map[i][j] = '.';
            }
        }
    }
}

void print_map() {
    pthread_mutex_lock(&map_mutex);
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == player_y && j == player_x) {
                printf("@");
            } else {
                printf("%c", map[i][j]);
            }
        }
        printf("\n");
    }
    pthread_mutex_unlock(&map_mutex);
}

void* move_player(void* arg) {
    int dx = *(int*)arg;
    int dy = *(int*)arg + 1;
    free(arg);

    while (1) {
        pthread_mutex_lock(&map_mutex);
        if (map[player_y + dy][player_x + dx] != '#') {
            player_x += dx;
            player_y += dy;
        }
        pthread_mutex_unlock(&map_mutex);
        sleep(1);
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    generate_map();

    player_x = WIDTH / 2;
    player_y = HEIGHT / 2;

    pthread_t threads[4];

    pthread_create(&threads[0], NULL, move_player, malloc(sizeof(int)));
    pthread_create(&threads[1], NULL, move_player, malloc(sizeof(int)));
    pthread_create(&threads[2], NULL, move_player, malloc(sizeof(int)));
    pthread_create(&threads[3], NULL, move_player, malloc(sizeof(int)));

    while (1) {
        print_map();
        sleep(1);
    }

    return 0;
}