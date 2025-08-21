//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_GHOSTS 5

typedef enum { EMPTY, WALL, FOOD, POWER, PLAYER, GHOST } Cell;

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    int alive;
} Ghost;

char board[HEIGHT][WIDTH];
Position player;
Ghost ghosts[MAX_GHOSTS];
int ghost_count = 0;
int score = 0;

void clearBoard() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i % 2 == 0 && j % 4 != 0) board[i][j] = WALL;
            else if ((i == 1 && j > 0 && j < WIDTH - 1) || (i == 3 && j > 0 && j < WIDTH - 1)) board[i][j] = FOOD;
            else board[i][j] = EMPTY;
        }
    }
    board[1][1] = PLAYER;
    player.x = 1;
    player.y = 1;
}

void addGhost(int x, int y) {
    if (ghost_count < MAX_GHOSTS) {
        ghosts[ghost_count].pos.x = x;
        ghosts[ghost_count].pos.y = y;
        ghosts[ghost_count].alive = 1;
        ghost_count++;
    }
}

void setupGame() {
    clearBoard();
    addGhost(3, 3);
    addGhost(5, 5);
    addGhost(7, 7);
}

void drawBoard() {
    printf("\033[H\033[J"); // Clear the screen
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            switch (board[i][j]) {
                case EMPTY: printf(" "); break;
                case WALL: printf("#"); break;
                case FOOD: printf("."); break;
                case POWER: printf("O"); break;
                case PLAYER: printf("P"); break;
                case GHOST: printf("G"); break;
            }
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void moveGhosts() {
    for (int i = 0; i < ghost_count; i++) {
        if (ghosts[i].alive) {
            int direction = rand() % 4;
            int new_x = ghosts[i].pos.x, new_y = ghosts[i].pos.y;
            switch (direction) {
                case 0: new_x -= 1; break; // Up
                case 1: new_x += 1; break; // Down
                case 2: new_y -= 1; break; // Left
                case 3: new_y += 1; break; // Right
            }
            if (new_x >= 0 && new_x < HEIGHT && new_y >= 0 && new_y < WIDTH &&
                board[new_x][new_y] != WALL) {
                board[ghosts[i].pos.x][ghosts[i].pos.y] = EMPTY;
                ghosts[i].pos.x = new_x;
                ghosts[i].pos.y = new_y;
                board[new_x][new_y] = GHOST;
            }
        }
    }
}

void updateGame(char input) {
    int new_x = player.x, new_y = player.y;
    switch (input) {
        case 'w': new_x -= 1; break; // Up
        case 's': new_x += 1; break; // Down
        case 'a': new_y -= 1; break; // Left
        case 'd': new_y += 1; break; // Right
    }

    if (new_x >= 0 && new_x < HEIGHT && new_y >= 0 && new_y < WIDTH &&
        board[new_x][new_y] != WALL) {
        if (board[new_x][new_y] == FOOD) {
            score++;
        } else if (board[new_x][new_y] == GHOST) {
            printf("Caught by a ghost! Game Over.\n");
            exit(0);
        }
        
        board[player.x][player.y] = EMPTY; // Clear current position
        player.x = new_x;
        player.y = new_y;
        board[new_x][new_y] = PLAYER;
    }
}

int main() {
    srand(time(0));
    setupGame();

    while (1) {
        drawBoard();
        moveGhosts();
        if (kbhit()) {
            char input = getchar();
            updateGame(input);
        }
        usleep(200000); // Sleep for 200 ms
    }

    return 0;
}