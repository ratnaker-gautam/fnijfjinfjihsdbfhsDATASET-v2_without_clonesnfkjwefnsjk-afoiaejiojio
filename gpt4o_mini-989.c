//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10

#define WALL '#'
#define FLOOR '.'
#define PLAYER '@'
#define EXIT 'E'

typedef struct {
    int x;
    int y;
} Position;

char map[MAP_HEIGHT][MAP_WIDTH];
Position player;

void initialize_map() {
    for (int i = 0; i < MAP_HEIGHT; ++i) {
        for (int j = 0; j < MAP_WIDTH; ++j) {
            if (i == 0 || i == MAP_HEIGHT - 1 || j == 0 || j == MAP_WIDTH - 1) {
                map[i][j] = WALL; // create a wall border
            } else {
                map[i][j] = (rand() % 4 == 0) ? WALL : FLOOR; // random fill of walls and floors
            }
        }
    }
    // Place Player and Exit
    player.x = rand() % (MAP_WIDTH - 2) + 1;
    player.y = rand() % (MAP_HEIGHT - 2) + 1;
    map[player.y][player.x] = PLAYER;
    
    int exit_x, exit_y;
    do {
        exit_x = rand() % (MAP_WIDTH - 2) + 1;
        exit_y = rand() % (MAP_HEIGHT - 2) + 1;
    } while(map[exit_y][exit_x] != FLOOR);
    map[exit_y][exit_x] = EXIT;
}

void print_map() {
    for (int i = 0; i < MAP_HEIGHT; ++i) {
        for (int j = 0; j < MAP_WIDTH; ++j) {
            putchar(map[i][j]);
        }
        putchar('\n');
    }
}

void move_player(int dx, int dy) {
    int new_x = player.x + dx;
    int new_y = player.y + dy;
    if (map[new_y][new_x] != WALL) {
        if (map[new_y][new_x] == EXIT) {
            printf("Congratulations! You've reached the exit!\n");
            exit(0);
        }
        map[player.y][player.x] = FLOOR; // clear old player position
        player.x = new_x;
        player.y = new_y;
        map[player.y][player.x] = PLAYER; // set new player position
    }
}

int main() {
    srand(time(NULL)); // seed the random number generator
    initialize_map();
    
    char command;
    printf("Welcome to the Rogue-like Game!\n");
    printf("Controls: (W) Up, (A) Left, (S) Down, (D) Right, (Q) Quit\n");
    
    while (1) {
        print_map();
        printf("Enter command: ");
        command = getchar();
        getchar(); // consume the newline character
        
        switch (command) {
            case 'w':
            case 'W':
                move_player(0, -1);
                break;
            case 'a':
            case 'A':
                move_player(-1, 0);
                break;
            case 's':
            case 'S':
                move_player(0, 1);
                break;
            case 'd':
            case 'D':
                move_player(1, 0);
                break;
            case 'q':
            case 'Q':
                printf("Thanks for playing!\n");
                return 0;
            default:
                printf("Invalid command!\n");
        }
    }

    return 0;
}