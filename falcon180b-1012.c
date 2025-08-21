//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    int x, y;
} Point;

Point player = {0, 0};
char map[HEIGHT][WIDTH];

void generate_map() {
    for(int i=0; i<HEIGHT; i++) {
        for(int j=0; j<WIDTH; j++) {
            map[i][j] = rand() % 2 == 0? '.' : '#';
        }
    }
}

void print_map() {
    for(int i=0; i<HEIGHT; i++) {
        for(int j=0; j<WIDTH; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

void move(int dx, int dy) {
    Point new_pos = {player.x + dx, player.y + dy};
    if(new_pos.x >= 0 && new_pos.x < WIDTH && new_pos.y >= 0 && new_pos.y < HEIGHT && map[new_pos.y][new_pos.x] == '.') {
        player.x = new_pos.x;
        player.y = new_pos.y;
    }
}

void *thread_func(void *arg) {
    srand(time(NULL));
    generate_map();
    print_map();

    while(1) {
        char input;
        scanf("%c", &input);

        switch(input) {
            case 'w': case 'W':
                move(0, -1);
                break;
            case's': case 'S':
                move(0, 1);
                break;
            case 'a': case 'A':
                move(-1, 0);
                break;
            case 'd': case 'D':
                move(1, 0);
                break;
            default:
                continue;
        }

        print_map();
    }

    return NULL;
}

int main() {
    pthread_t thread_id;
    pthread_create(&thread_id, NULL, thread_func, NULL);

    while(1) {
        usleep(100000);
    }

    return 0;
}