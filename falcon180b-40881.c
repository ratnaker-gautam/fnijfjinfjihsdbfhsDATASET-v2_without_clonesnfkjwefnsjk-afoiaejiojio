//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24

typedef struct {
    int x;
    int y;
} Point;

void generate_map(char map[HEIGHT][WIDTH]);
void print_map(char map[HEIGHT][WIDTH]);
void move(char map[HEIGHT][WIDTH], Point *player, char direction);
int main() {
    srand(time(NULL));
    char map[HEIGHT][WIDTH];
    generate_map(map);
    Point player = {0, 0};
    while (1) {
        system("clear");
        print_map(map);
        printf("You are %c\n", '@' + player.y * WIDTH + player.x);
        char input;
        scanf("%c", &input);
        move(map, &player, input);
    }
    return 0;
}

void generate_map(char map[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            map[i][j] = rand() % 2? '#' : '.';
        }
    }
}

void print_map(char map[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

void move(char map[HEIGHT][WIDTH], Point *player, char direction) {
    Point new_player = *player;
    switch (direction) {
        case 'w': --new_player.y; break;
        case's': ++new_player.y; break;
        case 'a': --new_player.x; break;
        case 'd': ++new_player.x; break;
    }
    if (map[new_player.y][new_player.x] == '.') {
        *player = new_player;
    }
}