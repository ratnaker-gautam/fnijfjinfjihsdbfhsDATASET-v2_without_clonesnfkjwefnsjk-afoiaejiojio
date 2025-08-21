//GPT-4o-mini DATASET v1.0 Category: Game ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SIZE 10
#define TREASURE_COUNT 5
#define MONSTER_COUNT 3

typedef struct {
    int x, y;
} Position;

char maze[MAX_SIZE][MAX_SIZE];
Position player, treasures[TREASURE_COUNT], monsters[MONSTER_COUNT];
int treasure_collected = 0;

void initialize_maze() {
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            maze[i][j] = '.';
        }
    }

    // Place treasures
    for (int i = 0; i < TREASURE_COUNT; i++) {
        int x, y;
        do {
            x = rand() % MAX_SIZE;
            y = rand() % MAX_SIZE;
        } while (maze[x][y] != '.');
        maze[x][y] = 'T';
        treasures[i] = (Position){x, y};
    }

    // Place monsters
    for (int i = 0; i < MONSTER_COUNT; i++) {
        int x, y;
        do {
            x = rand() % MAX_SIZE;
            y = rand() % MAX_SIZE;
        } while (maze[x][y] != '.');
        maze[x][y] = 'M';
        monsters[i] = (Position){x, y};
    }

    // Initialize player position
    player.x = rand() % MAX_SIZE;
    player.y = rand() % MAX_SIZE;
    while (maze[player.x][player.y] != '.') {
        player.x = rand() % MAX_SIZE;
        player.y = rand() % MAX_SIZE;
    }
}

void display_maze() {
    printf("Current Maze:\n");
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            if (i == player.x && j == player.y)
                printf("P ");
            else
                printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
    printf("Treasures collected: %d\n", treasure_collected);
}

void move_player(char direction) {
    int new_x = player.x;
    int new_y = player.y;

    switch (direction) {
        case 'w': new_x--; break; // Move up
        case 's': new_x++; break; // Move down
        case 'a': new_y--; break; // Move left
        case 'd': new_y++; break; // Move right
        default: printf("Invalid move!\n"); return;
    }

    // Check boundaries
    if (new_x >= 0 && new_x < MAX_SIZE && new_y >= 0 && new_y < MAX_SIZE) {
        player.x = new_x;
        player.y = new_y;

        // Check for treasures or monsters
        if (maze[player.x][player.y] == 'T') {
            treasure_collected++;
            maze[player.x][player.y] = '.'; // Remove treasure from maze
            printf("You collected a treasure!\n");
        } else if (maze[player.x][player.y] == 'M') {
            printf("Oh no! A monster caught you! Game over.\n");
            exit(0);
        }
    } else {
        printf("You can't move outside the maze!\n");
    }
}

int main() {
    srand(time(NULL));
    initialize_maze();
    char command;

    while (1) {
        display_maze();
        printf("Enter your move (w/a/s/d): ");
        scanf(" %c", &command);
        move_player(command);
    }

    return 0;
}