//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10

// Define the map
char map[MAP_HEIGHT][MAP_WIDTH] = {
    "X------------------X",
    "X---X--------------X",
    "X------------------X",
    "X------------------X",
    "X------------------X",
    "X------------------X",
    "X------------------X",
    "X------------------X",
    "X------------------X",
    "X------------------X"
};

// Define the player position
int player_x = 0;
int player_y = 0;

// Define the function prototypes
void draw_map();
void move_player(int direction);
int get_player_position();

int main() {
    int running = 1;
    int player_position;

    while (running) {
        system("clear"); // Clear the console screen
        draw_map();
        player_position = get_player_position();
        printf("Player position: (%d, %d)\n", player_position / MAP_WIDTH, player_position % MAP_WIDTH);

        char input;
        scanf("%c", &input);

        switch (input) {
            case 'w':
                move_player(0);
                break;
            case 'a':
                move_player(1);
                break;
            case's':
                move_player(2);
                break;
            case 'd':
                move_player(3);
                break;
            default:
                printf("Invalid input.\n");
        }

        draw_map();
        player_position = get_player_position();
        printf("Player position: (%d, %d)\n", player_position / MAP_WIDTH, player_position % MAP_WIDTH);
    }

    return 0;
}

void draw_map() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

void move_player(int direction) {
    switch (direction) {
        case 0: // Up
            if (player_y > 0 && map[player_y - 1][player_x]!= 'X') {
                player_y--;
            }
            break;
        case 1: // Left
            if (player_x > 0 && map[player_y][player_x - 1]!= 'X') {
                player_x--;
            }
            break;
        case 2: // Down
            if (player_y < MAP_HEIGHT - 1 && map[player_y + 1][player_x]!= 'X') {
                player_y++;
            }
            break;
        case 3: // Right
            if (player_x < MAP_WIDTH - 1 && map[player_y][player_x + 1]!= 'X') {
                player_x++;
            }
            break;
    }
}

int get_player_position() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            if (map[i][j] == '@') {
                return i * MAP_WIDTH + j;
            }
        }
    }
    return -1;
}