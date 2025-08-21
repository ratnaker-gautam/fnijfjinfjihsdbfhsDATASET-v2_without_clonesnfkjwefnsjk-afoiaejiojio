//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define INVADERS_ROWS 3
#define INVADERS_COLS 10
#define INITIAL_LIVES 3

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position position;
    int isAlive;
} Player;

typedef struct {
    Position position;
    int isAlive;
} Invader;

Player player;
Invader invaders[INVADERS_ROWS][INVADERS_COLS];
int score = 0;
int lives = INITIAL_LIVES;

void initializeGame() {
    player.position.x = WIDTH / 2;
    player.position.y = HEIGHT - 1;
    player.isAlive = 1;

    for (int i = 0; i < INVADERS_ROWS; i++)
        for (int j = 0; j < INVADERS_COLS; j++) {
            invaders[i][j].position.x = j * 4 + 2;
            invaders[i][j].position.y = i + 1;
            invaders[i][j].isAlive = 1;
        }
}

void drawPlayer() {
    move(player.position.y, player.position.x);
    addch('^');
}

void drawInvaders() {
    for (int i = 0; i < INVADERS_ROWS; i++)
        for (int j = 0; j < INVADERS_COLS; j++) {
            if (invaders[i][j].isAlive) {
                move(invaders[i][j].position.y, invaders[i][j].position.x);
                addch('V');
            }
        }
}

void drawScore() {
    move(0, 0);
    printw("Score: %d", score);
    printw(" Lives: %d", lives);
}

void movePlayer(int dx) {
    if (player.position.x + dx >= 1 && player.position.x + dx < WIDTH - 1)
        player.position.x += dx;
}

void updateInvaders() {
    for (int i = 0; i < INVADERS_ROWS; i++)
        for (int j = 0; j < INVADERS_COLS; j++)
            if (invaders[i][j].isAlive)
                invaders[i][j].position.y++;
}

void shoot() {
    Position shot = { player.position.x, player.position.y - 1 };
    while (shot.y >= 1) {
        for (int i = 0; i < INVADERS_ROWS; i++)
            for (int j = 0; j < INVADERS_COLS; j++)
                if (invaders[i][j].isAlive && invaders[i][j].position.x == shot.x && invaders[i][j].position.y == shot.y) {
                    invaders[i][j].isAlive = 0;
                    score += 100;
                    return;
                }
        shot.y--;
        usleep(50000); // Delay to simulate shot speed
        move(shot.y + 1, shot.x);
        addch(' ');
        move(shot.y, shot.x);
        addch('*');
    }
}

void gameLoop() {
    int ch;
    while (player.isAlive) {
        clear();
        drawScore();
        drawPlayer();
        drawInvaders();
        refresh();

        if ((ch = getch()) == 'q') break; // Quit
        if (ch == 'a') movePlayer(-1);    // Move left
        if (ch == 'd') movePlayer(1);     // Move right
        if (ch == ' ') shoot();            // Shoot

        updateInvaders();
        // Check for collisions: if invaders reach player
        for (int i = 0; i < INVADERS_COLS; i++) {
            if (invaders[INVADERS_ROWS - 1][i].isAlive && invaders[INVADERS_ROWS - 1][i].position.y >= player.position.y) {
                player.isAlive = 0; // Game over
                break;
            }
        }
        usleep(200000); // Game speed
    }
}

int main() {
    srand(time(NULL));
    initscr();              // Start curses mode
    noecho();               // Don't echo pressed keys
    cbreak();              // Disable line buffering
    nodelay(stdscr, TRUE); // Non-blocking input
    keypad(stdscr, TRUE);  // Enable special keys

    initializeGame();
    gameLoop();

    endwin(); // End curses mode
    printf("Game Over! Final Score: %d\n", score);
    return 0;
}