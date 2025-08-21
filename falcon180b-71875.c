//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Globals
int player_x, player_y, map_size;
char map[100][100];

// Function Prototypes
void generate_map();
void print_map();
void move_player(int dx, int dy);
int in_bounds(int x, int y);

int main() {
    srand(time(NULL));
    map_size = 20;
    generate_map();
    player_x = 0;
    player_y = 0;

    while(1) {
        system("clear");
        print_map();
        move_player(0, 1);
        usleep(100000);
    }

    return 0;
}

void generate_map() {
    for(int i = 0; i < map_size; i++) {
        for(int j = 0; j < map_size; j++) {
            map[i][j] = rand() % 2 == 0? '.' : '#';
        }
    }
}

void print_map() {
    for(int i = 0; i < map_size; i++) {
        for(int j = 0; j < map_size; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

void move_player(int dx, int dy) {
    if(in_bounds(player_x + dx, player_y + dy)) {
        player_x += dx;
        player_y += dy;
    }
}

int in_bounds(int x, int y) {
    return x >= 0 && x < map_size && y >= 0 && y < map_size;
}