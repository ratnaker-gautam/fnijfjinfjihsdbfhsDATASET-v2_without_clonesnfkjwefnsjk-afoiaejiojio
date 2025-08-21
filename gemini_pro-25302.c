//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define MAP_WIDTH 80
#define MAP_HEIGHT 25
#define NUM_THREADS 4

typedef struct {
    int x;
    int y;
    int tile;
} MapTile;

MapTile map[MAP_WIDTH][MAP_HEIGHT];

void *generate_map(void *args) {
    int i, j;
    for (i = 0; i < MAP_WIDTH; i++) {
        for (j = 0; j < MAP_HEIGHT; j++) {
            map[i][j].x = i;
            map[i][j].y = j;
            map[i][j].tile = rand() % 10;
        }
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    pthread_t threads[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, generate_map, NULL);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < MAP_WIDTH; i++) {
        for (int j = 0; j < MAP_HEIGHT; j++) {
            printf("%d ", map[i][j].tile);
        }
        printf("\n");
    }

    return 0;
}