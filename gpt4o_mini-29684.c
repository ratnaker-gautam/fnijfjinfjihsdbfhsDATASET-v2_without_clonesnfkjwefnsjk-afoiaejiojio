//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_SIZE 10
#define TREASURE_COUNT 5
#define TRAP_COUNT 3

typedef struct {
    int x;
    int y;
} Position;

char maze[MAZE_SIZE][MAZE_SIZE];
Position player;
int treasuresFound = 0;

void initializeMaze() {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            maze[i][j] = '.';
        }
    }
    
    // Place player at starting position
    player.x = 0;
    player.y = 0;
    maze[player.x][player.y] = 'P'; // P for Player
    
    // Randomly place treasures
    for (int i = 0; i < TREASURE_COUNT; i++) {
        int x, y;
        do {
            x = rand() % MAZE_SIZE;
            y = rand() % MAZE_SIZE;
        } while (maze[x][y] != '.'); // Ensure no overlap
        maze[x][y] = 'T'; // T for Treasure
    }

    // Randomly place traps
    for (int i = 0; i < TRAP_COUNT; i++) {
        int x, y;
        do {
            x = rand() % MAZE_SIZE;
            y = rand() % MAZE_SIZE;
        } while (maze[x][y] != '.'); // Ensure no overlap
        maze[x][y] = 'X'; // X for Trap
    }
}

void printMaze() {
    printf("\n");
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
    printf("Treasures Found: %d\n", treasuresFound);
}

void movePlayer(char direction) {
    int newX = player.x;
    int newY = player.y;

    if (direction == 'w') newX--; // Up
    else if (direction == 's') newX++; // Down
    else if (direction == 'a') newY--; // Left
    else if (direction == 'd') newY++; // Right

    // Check for boundaries
    if (newX < 0 || newX >= MAZE_SIZE || newY < 0 || newY >= MAZE_SIZE) {
        printf("You hit a wall! Try a different direction.\n");
        return;
    }

    // Move player to new position
    if (maze[newX][newY] == 'T') {
        treasuresFound++;
        printf("You found a treasure! Total treasures found: %d\n", treasuresFound);
    }
    else if (maze[newX][newY] == 'X') {
        printf("Oh no! You stepped on a trap! Game Over!\n");
        exit(0);
    }

    // Update maze and player's position
    maze[player.x][player.y] = '.';
    player.x = newX;
    player.y = newY;
    maze[player.x][player.y] = 'P'; // Update player's position in maze
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    printf("Welcome to Mystical Maze Adventure!\n");
    
    initializeMaze();
    
    while (1) {
        printMaze();
        printf("Move your player using 'w' (up), 's' (down), 'a' (left), 'd' (right). ");
        printf("Press 'q' to quit.\n");
        
        char move;
        scanf(" %c", &move); // Notice the space before %c to catch newline from previous input

        if (move == 'q') {
            printf("Thanks for playing! You found %d treasures!\n", treasuresFound);
            break;
        }

        movePlayer(move);
    }
    
    return 0;
}