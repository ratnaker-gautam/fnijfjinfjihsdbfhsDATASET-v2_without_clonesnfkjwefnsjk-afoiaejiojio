//GPT-4o-mini DATASET v1.0 Category: Game ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5
#define MAX_ITEMS 3
#define TRAP 'T'
#define EXIT 'E'
#define EMPTY ' '
#define PLAYER 'P'
#define ITEM 'I'

// Define the player's structure
typedef struct {
    int x;
    int y;
    int score;
} Player;

// Initialize the maze with walls, traps, items, and an exit
void initializeMaze(char maze[SIZE][SIZE], Player *player) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            maze[i][j] = EMPTY;
        }
    }

    // Set walls
    for (int i = 0; i < SIZE; i++) {
        maze[i][0] = maze[i][SIZE - 1] = '#';  // Left and right walls
        maze[0][i] = maze[SIZE - 1][i] = '#';  // Top and bottom walls
    }

    // Set traps, items, and exit
    srand(time(0));
    for (int i = 0; i < MAX_ITEMS; i++) {
        int x = rand() % (SIZE - 2) + 1; // Only inside the maze
        int y = rand() % (SIZE - 2) + 1; // Only inside the maze
        if (maze[x][y] == EMPTY) {
            maze[x][y] = ITEM;
        }
    }

    // Set an exit
    int exitX, exitY;
    do {
        exitX = rand() % (SIZE - 2) + 1;
        exitY = rand() % (SIZE - 2) + 1;
    } while (maze[exitX][exitY] != EMPTY);
    maze[exitX][exitY] = EXIT;

    // Set player starting position
    player->x = 1;
    player->y = 1;
    player->score = 0;
    maze[player->x][player->y] = PLAYER;
}

// Draw the maze
void drawMaze(char maze[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

// Move the player within the maze
int movePlayer(char maze[SIZE][SIZE], Player *player, int dx, int dy) {
    int newX = player->x + dx;
    int newY = player->y + dy;

    if (maze[newX][newY] != '#' && newX >= 0 && newY >= 0 && newX < SIZE && newY < SIZE) {
        // Handle items and traps
        if (maze[newX][newY] == ITEM) {
            player->score += 10; // Collect points
            printf("You collected an item! Score: %d\n", player->score);
        } else if (maze[newX][newY] == TRAP) {
            player->score -= 5; // Lose points
            printf("You fell into a trap! Score: %d\n", player->score);
        } else if (maze[newX][newY] == EXIT) {
            printf("Congratulations! You've found the exit! Final Score: %d\n", player->score);
            return 0; // Game over
        }
        
        // Update maze
        maze[player->x][player->y] = EMPTY; // Clear the old position
        player->x = newX;
        player->y = newY;
        maze[player->x][player->y] = PLAYER; // Set new position
    } else {
        printf("Invalid move!\n");
    }
    return 1; // Continue game
}

int main() {
    char maze[SIZE][SIZE];
    Player player;

    initializeMaze(maze, &player);

    char command[10];
    int gameStatus = 1;

    while (gameStatus) {
        drawMaze(maze);
        printf("Enter your move (WASD or quit): ");
        scanf("%s", command);

        if (command[0] == 'q') {
            printf("Thanks for playing! Final Score: %d\n", player.score);
            break;
        }

        switch (command[0]) {
            case 'w':
                gameStatus = movePlayer(maze, &player, -1, 0);
                break;
            case 'a':
                gameStatus = movePlayer(maze, &player, 0, -1);
                break;
            case 's':
                gameStatus = movePlayer(maze, &player, 1, 0);
                break;
            case 'd':
                gameStatus = movePlayer(maze, &player, 0, 1);
                break;
            default:
                printf("Invalid command! Use WASD or 'quit'.\n");
        }
    }
    
    return 0;
}