//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define WALL '#'
#define PATH ' '
#define PLAYER '@'

typedef struct {
    int x;
    int y;
} Player;

void initializeMaze(char maze[HEIGHT][WIDTH]);
void printMaze(char maze[HEIGHT][WIDTH], Player player);
void generateMaze(char maze[HEIGHT][WIDTH], int x, int y);
int isValidMove(int x, int y);
void movePlayer(Player *player, char maze[HEIGHT][WIDTH], char direction);
void revealMaze(char maze[HEIGHT][WIDTH]);

int main() {
    char maze[HEIGHT][WIDTH];
    Player player = { 1, 1 }; // Starting position of player

    srand(time(NULL));
    initializeMaze(maze);
    generateMaze(maze, 1, 1);
    
    // Main game loop
    char command;
    while (1) {
        system("clear"); // Clear the console for Linux
        printMaze(maze, player);
        
        if (maze[player.y][player.x] != PATH) {
            printf("You've hit a wall! You can't go that way.\n");
            movePlayer(&player, 0, 0); // Reset on hitting wall
        }
        
        printf("Controls: W (up), A (left), S (down), D (right), Q (quit)\n");
        scanf(" %c", &command);
        
        if (command == 'q') {
            break;
        } else if (command == 'w') {
            movePlayer(&player, maze, 'w');
        } else if (command == 's') {
            movePlayer(&player, maze, 's');
        } else if (command == 'a') {
            movePlayer(&player, maze, 'a');
        } else if (command == 'd') {
            movePlayer(&player, maze, 'd');
        }
    }
    
    return 0;
}

void initializeMaze(char maze[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == 0 || x == WIDTH - 1 || y == 0 || y == HEIGHT - 1) {
                maze[y][x] = WALL; // Create a boundary of walls
            } else {
                maze[y][x] = WALL; // Initially fill with walls
            }
        }
    }
}

void printMaze(char maze[HEIGHT][WIDTH], Player player) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == player.x && y == player.y) {
                printf("%c", PLAYER); // Print the player
            } else {
                printf("%c", maze[y][x]); // Print the maze
            }
        }
        printf("\n");
    }
}

void generateMaze(char maze[HEIGHT][WIDTH], int x, int y) {
    int dx[4] = { 1, 0, -1, 0 };
    int dy[4] = { 0, 1, 0, -1 };
    int dir[4] = { 0, 1, 2, 3 };
    
    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int r = rand() % 4;
        int temp = dir[i];
        dir[i] = dir[r];
        dir[r] = temp;
    }

    for (int i = 0; i < 4; i++) {
        int nx = x + dx[dir[i]] * 2;
        int ny = y + dy[dir[i]] * 2;
        
        if (isValidMove(nx, ny)) {
            maze[y + dy[dir[i]]][x + dx[dir[i]]] = PATH; // Carve a path
            maze[ny][nx] = PATH; // Carve the next cell
            generateMaze(maze, nx, ny); // Recursively generate the maze
        }
    }
}

int isValidMove(int x, int y) {
    return (x > 0 && x < WIDTH - 1 && y > 0 && y < HEIGHT - 1);
}

void movePlayer(Player *player, char maze[HEIGHT][WIDTH], char direction) {
    int nextX = player->x;
    int nextY = player->y;

    // Update next position based on input direction
    if (direction == 'w') nextY--;
    else if (direction == 's') nextY++;
    else if (direction == 'a') nextX--;
    else if (direction == 'd') nextX++;

    // Check if next position is valid
    if (isValidMove(nextX, nextY) && maze[nextY][nextX] == PATH) {
        player->x = nextX;
        player->y = nextY; // Move to new position
    }
}