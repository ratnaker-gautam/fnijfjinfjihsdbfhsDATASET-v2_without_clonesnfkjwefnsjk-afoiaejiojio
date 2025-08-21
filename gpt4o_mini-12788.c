//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: sophisticated
#include <ncurses.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define PACMAN 'C'
#define GHOST 'G'
#define FOOD '.'

typedef struct {
    int x, y;
} Position;

char gameField[HEIGHT][WIDTH];
Position pacman;
Position ghost;
int score = 0;
int gameOver = 0;

void initializeGame() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                gameField[i][j] = '#'; // Wall
            } else {
                gameField[i][j] = FOOD; // Food
            }
        }
    }
    
    pacman.x = WIDTH / 4;
    pacman.y = HEIGHT / 2;
    ghost.x = 3 * WIDTH / 4;
    ghost.y = HEIGHT / 2;

    gameField[pacman.y][pacman.x] = PACMAN;
    gameField[ghost.y][ghost.x] = GHOST;
}

void drawGame() {
    clear();
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            mvaddch(i, j, gameField[i][j]);
        }
    }
    mvprintw(HEIGHT, 0, "Score: %d", score);
    mvprintw(HEIGHT + 1, 0, "Use WASD to move, Q to quit.");
    refresh();
}

void moveGhost() {
    int deltaX = (pacman.x > ghost.x) ? 1 : -1;
    int deltaY = (pacman.y > ghost.y) ? 1 : -1;
    
    if (ghost.x + deltaX != pacman.x || ghost.y != pacman.y) {
        ghost.x += deltaX;
    }
    if (ghost.y + deltaY != pacman.y || ghost.x != pacman.x) {
        ghost.y += deltaY;
    }
    
    if (ghost.x == pacman.x && ghost.y == pacman.y) {
        gameOver = 1; // Pac-Man got caught
    }

    gameField[ghost.y][ghost.x] = GHOST;
}

void movePacman(int key) {
    gameField[pacman.y][pacman.x] = FOOD; // Eat the food

    if (key == 'w' && gameField[pacman.y - 1][pacman.x] != '#') {
        pacman.y--;
    } else if (key == 's' && gameField[pacman.y + 1][pacman.x] != '#') {
        pacman.y++;
    } else if (key == 'a' && gameField[pacman.y][pacman.x - 1] != '#') {
        pacman.x--;
    } else if (key == 'd' && gameField[pacman.y][pacman.x + 1] != '#') {
        pacman.x++;
    }

    if (gameField[pacman.y][pacman.x] == FOOD) {
        score++;
    }

    gameField[pacman.y][pacman.x] = PACMAN; // Update pacman's position
}

int main() {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    
    initializeGame();

    while (!gameOver) {
        drawGame();
        int key = getch();

        if (key == 'q') {
            break; // Quit the game
        }

        movePacman(key);
        moveGhost();
        usleep(200000); // Control the game's speed
    }

    endwin(); // End ncurses mode
    if (gameOver) {
        printf("Game Over! Your score: %d\n", score);
    }

    return 0;
}