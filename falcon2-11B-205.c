//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

int maze[20][20];
int start = 0, end = 0, current = 0;
int width = 20, height = 20;

void *maze_generator(void *arg) {
    int x = (int)arg;
    int y = (int)arg;
    while(1) {
        if (x >= width || y >= height) break;
        if (maze[x][y] == 1) {
            maze[x][y] = 0;
            pthread_t thread;
            pthread_create(&thread, NULL, maze_generator, (void *)x+1);
            pthread_create(&thread, NULL, maze_generator, (void *)y+1);
        }
        if (maze[x][y] == 0) {
            maze[x][y] = 1;
            break;
        }
        if (maze[x][y] == 2) {
            break;
        }
    }
    pthread_exit(NULL);
}

int main() {
    int i, j;
    int n;
    pthread_t threads[20];
    srand(time(NULL));
    for(i = 0; i < 20; i++) {
        for(j = 0; j < 20; j++) {
            maze[i][j] = 2;
        }
    }
    for(i = 0; i < 20; i++) {
        for(j = 0; j < 20; j++) {
            if (maze[i][j] == 2) {
                start = i;
                end = j;
            }
        }
    }
    pthread_t thread;
    pthread_create(&thread, NULL, maze_generator, (void *)start);
    pthread_create(&thread, NULL, maze_generator, (void *)end);
    pthread_join(thread, NULL);
    for(i = 0; i < 20; i++) {
        for(j = 0; j < 20; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
    return 0;
}