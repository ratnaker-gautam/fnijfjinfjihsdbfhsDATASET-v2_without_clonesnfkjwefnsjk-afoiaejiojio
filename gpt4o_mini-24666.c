//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 21
#define HEIGHT 21

#define WALL '#'
#define PATH ' '
#define START 'S'
#define END 'E'
#define VISITED '.'

typedef struct {
    int x, y;
} Position;

char maze[HEIGHT][WIDTH];

void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = WALL;
            } else {
                maze[y][x] = PATH;
            }
        }
    }
}

void carvePath(int x, int y) {
    int directions[4][2] = {
        { 0, -2 },   // North
        { 2, 0 },    // East
        { 0, 2 },    // South
        { -2, 0 }    // West
    };

    // Shuffle directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int tempX = directions[i][0];
        int tempY = directions[i][1];
        directions[i][0] = directions[j][0];
        directions[i][1] = directions[j][1];
        directions[j][0] = tempX;
        directions[j][1] = tempY;
    }

    for (int i = 0; i < 4; i++) {
        int newX = x + directions[i][0];
        int newY = y + directions[i][1];

        if (newX > 0 && newY > 0 && newX < WIDTH - 1 && newY < HEIGHT - 1 && maze[newY][newX] == PATH) {
            maze[newY][newX] = PATH;
            maze[y + directions[i][0] / 2][x + directions[i][1] / 2] = PATH;
            carvePath(newX, newY);
        }
    }
}

void generateMaze() {
    srand((unsigned int)time(NULL));
    initializeMaze();
    maze[1][1] = START;
    carvePath(1, 1);
    maze[HEIGHT - 2][WIDTH - 2] = END;
}

void printMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", maze[y][x]);
        }
        printf("\n");
    }
}

bool isMoveValid(Position pos){
    return (pos.x > 0 && pos.x < WIDTH && pos.y > 0 && pos.y < HEIGHT && (maze[pos.y][pos.x] == PATH || maze[pos.y][pos.x] == END));
}

int main() {
    Position player = {1, 1};
    char input;

    generateMaze();

    while (true) {
        printMaze();
        printf("Use WASD to move (W: up, A: left, S: down, D: right). Your Position: (%d, %d)\n", player.x, player.y);
        printf("Press 'Q' to exit.\n");
        
        input = getchar();
        while (getchar() != '\n'); // To flush the buffer
        
        Position newPlayer = player;

        switch (input) {
            case 'W': case 'w':
                newPlayer.y -= 1;
                break;
            case 'A': case 'a':
                newPlayer.x -= 1;
                break;
            case 'S': case 's':
                newPlayer.y += 1;
                break;
            case 'D': case 'd':
                newPlayer.x += 1;
                break;
            case 'Q': case 'q':
                exit(0);
            default:
                continue;
        }

        if (isMoveValid(newPlayer)) {
            player = newPlayer;

            // Mark the previous position as visited
            if (maze[player.y][player.x] != START && maze[player.y][player.x] != END) {
                maze[player.y][player.x] = VISITED;
            }

            if (maze[player.y][player.x] == END) {
                printf("Congratulations! You've reached the end of the maze!\n");
                break;
            }
        }
    }

    return 0;
}