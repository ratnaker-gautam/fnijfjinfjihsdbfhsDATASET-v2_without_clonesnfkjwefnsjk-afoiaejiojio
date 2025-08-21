//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

char map[HEIGHT][WIDTH];

int player_x, player_y;
int dest_x, dest_y;

const char *obstacles[] = {"*", "#", "@", "$", "%", "^", "&", "~", "!", "?"};
const int num_obstacles = sizeof(obstacles) / sizeof(char *);

void generate_map() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                map[i][j] = '*';
            } else {
                map[i][j] = ' ';
            }
        }
    }

    for (int i = 0; i < num_obstacles; i++) {
        int x = rand() % (WIDTH - 2) + 1;
        int y = rand() % (HEIGHT - 2) + 1;
        map[y][x] = obstacles[i];
    }

    player_x = rand() % (WIDTH - 2) + 1;
    player_y = rand() % (HEIGHT - 2) + 1;

    dest_x = rand() % (WIDTH - 2) + 1;
    dest_y = rand() % (HEIGHT - 2) + 1;
}

void print_map() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == player_y && j == player_x) {
                printf("P");
            } else if (i == dest_y && j == dest_x) {
                printf("D");
            } else {
                printf("%c", map[i][j]);
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    generate_map();

    int running = 1;
    while (running) {
        print_map();

        char input = getchar();
        switch (input) {
            case 'w':
                if (map[player_y - 1][player_x] != '*') {
                    player_y--;
                }
                break;
            case 'a':
                if (map[player_y][player_x - 1] != '*') {
                    player_x--;
                }
                break;
            case 's':
                if (map[player_y + 1][player_x] != '*') {
                    player_y++;
                }
                break;
            case 'd':
                if (map[player_y][player_x + 1] != '*') {
                    player_x++;
                }
                break;
            case 'q':
                running = 0;
                break;
        }

        if (player_x == dest_x && player_y == dest_y) {
            printf("You reached your destination!\n");
            running = 0;
        }
    }

    return 0;
}