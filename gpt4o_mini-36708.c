//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <pthread.h>

#define WIDTH 21
#define HEIGHT 21

char maze[HEIGHT][WIDTH];
int player1_x, player1_y;
int player2_x, player2_y;

void initializeMaze() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x % 2 == 0 || y % 2 == 0) {
                maze[y][x] = '#';
            } else {
                maze[y][x] = ' ';
            }
        }
    }
}

void carvePath(int x, int y) {
    maze[y][x] = ' ';
    int directions[4][2] = {
        {2, 0},   // down
        {0, 2},   // right
        {-2, 0},  // up
        {0, -2}   // left
    };
    for (int i = 0; i < 4; i++) {
        int d = rand() % 4;
        int temp[2] = {directions[i][0], directions[i][1]};
        directions[i][0] = directions[d][0];
        directions[i][1] = directions[d][1];
        directions[d][0] = temp[0];
        directions[d][1] = temp[1];
    }

    for (int i = 0; i < 4; i++) {
        int nx = x + directions[i][0];
        int ny = y + directions[i][1];
        if (nx > 0 && nx < WIDTH && ny > 0 && ny < HEIGHT && maze[ny][nx] == ' ') {
            continue;
        }
        if (nx > 0 && nx < WIDTH && ny > 0 && ny < HEIGHT) {
            maze[y + directions[i][1] / 2][x + directions[i][0] / 2] = ' ';
            carvePath(nx, ny);
        }
    }
}

void generateMaze() {
    srand(time(NULL));
    initializeMaze();
    carvePath(1, 1);
}

void displayMaze() {
    printf("\e[1;1H\e[2J"); // Clear screen
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == player1_x && y == player1_y) {
                printf("1");
            } else if (x == player2_x && y == player2_y) {
                printf("2");
            } else {
                printf("%c", maze[y][x]);
            }
        }
        printf("\n");
    }
}

void* playerMovement(void* playerNum) {
    int* player = (int*)playerNum;
    char input;
    while (1) {
        input = getchar();
        if (*player == 1) {
            if (input == 'w' && maze[player1_y - 1][player1_x] != '#') player1_y--;
            else if (input == 's' && maze[player1_y + 1][player1_x] != '#') player1_y++;
            else if (input == 'a' && maze[player1_y][player1_x - 1] != '#') player1_x--;
            else if (input == 'd' && maze[player1_y][player1_x + 1] != '#') player1_x++;
        } else {
            if (input == 'i' && maze[player2_y - 1][player2_x] != '#') player2_y--;
            else if (input == 'k' && maze[player2_y + 1][player2_x] != '#') player2_y++;
            else if (input == 'j' && maze[player2_y][player2_x - 1] != '#') player2_x--;
            else if (input == 'l' && maze[player2_y][player2_x + 1] != '#') player2_x++;
        }
        displayMaze();
    }
}

int main() {
    player1_x = 1; player1_y = 1;
    player2_x = 3; player2_y = 1; // Start positions for players
    
    generateMaze();
    displayMaze();

    pthread_t thread1, thread2;
    pthread_create(&thread1, NULL, playerMovement, (void*)&(int){1});
    pthread_create(&thread2, NULL, playerMovement, (void*)&(int){2});

    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    return 0;
}