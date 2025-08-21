//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

char map[WIDTH][HEIGHT];
int player_x, player_y;
int monsters[10][2];

void generate_map() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            map[i][j] = '.';
        }
    }

    for (int i = 0; i < 10; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        map[x][y] = 'M';
        monsters[i][0] = x;
        monsters[i][1] = y;
    }

    player_x = rand() % WIDTH;
    player_y = rand() % HEIGHT;
    map[player_x][player_y] = '@';
}

void print_map() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

void move_player(int dx, int dy) {
    int new_x = player_x + dx;
    int new_y = player_y + dy;

    if (new_x < 0 || new_x >= WIDTH || new_y < 0 || new_y >= HEIGHT) {
        return;
    }

    if (map[new_x][new_y] == 'M') {
        printf("You died!\n");
        exit(0);
    }

    map[player_x][player_y] = '.';
    player_x = new_x;
    player_y = new_y;
    map[player_x][player_y] = '@';
}

void move_monsters() {
    for (int i = 0; i < 10; i++) {
        int dx = rand() % 3 - 1;
        int dy = rand() % 3 - 1;

        int new_x = monsters[i][0] + dx;
        int new_y = monsters[i][1] + dy;

        if (new_x < 0 || new_x >= WIDTH || new_y < 0 || new_y >= HEIGHT) {
            continue;
        }

        if (map[new_x][new_y] == '@') {
            printf("You died!\n");
            exit(0);
        }

        map[monsters[i][0]][monsters[i][1]] = '.';
        monsters[i][0] = new_x;
        monsters[i][1] = new_y;
        map[monsters[i][0]][monsters[i][1]] = 'M';
    }
}

int main() {
    srand(time(NULL));

    generate_map();
    print_map();

    while (1) {
        char input = getchar();

        switch (input) {
            case 'w':
                move_player(0, -1);
                break;
            case 'a':
                move_player(-1, 0);
                break;
            case 's':
                move_player(0, 1);
                break;
            case 'd':
                move_player(1, 0);
                break;
        }

        move_monsters();
        print_map();
    }

    return 0;
}