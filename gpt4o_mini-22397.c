//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ncurses.h>

#define WIDTH 20
#define HEIGHT 10
#define EMPTY ' '
#define DOT '.'
#define PACMAN 'P'
#define GHOST 'G'

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
} Pacman;

typedef struct {
    Position pos;
} Ghost;

typedef struct {
    char grid[HEIGHT][WIDTH];
    Pacman pacman;
    Ghost ghost;
    int score;
} Game;

void initializeGame(Game* game) {
    // Initialize pacman and ghost positions
    game->pacman.pos.x = 1;
    game->pacman.pos.y = 1;

    game->ghost.pos.x = WIDTH - 2;
    game->ghost.pos.y = HEIGHT - 2;

    game->score = 0;

    // Fill the grid with dots
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == game->pacman.pos.x && y == game->pacman.pos.y) {
                game->grid[y][x] = PACMAN;
            } else if (x == game->ghost.pos.x && y == game->ghost.pos.y) {
                game->grid[y][x] = GHOST;
            } else {
                game->grid[y][x] = DOT;
            }
        }
    }
}

void renderGame(Game* game) {
    clear();
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            mvaddch(y, x, game->grid[y][x]);
        }
    }
    mvprintw(HEIGHT, 0, "Score: %d", game->score);
    refresh();
}

void updatePacman(Game* game, int newX, int newY) {
    if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT) {
        if (game->grid[newY][newX] == DOT) {
            game->score++;
        }
        game->grid[game->pacman.pos.y][game->pacman.pos.x] = EMPTY;
        game->pacman.pos.x = newX;
        game->pacman.pos.y = newY;
        game->grid[newY][newX] = PACMAN;
    }
}

void moveGhost(Game* game) {
    if (game->ghost.pos.x > game->pacman.pos.x) {
        game->ghost.pos.x--;
    } else if (game->ghost.pos.x < game->pacman.pos.x) {
        game->ghost.pos.x++;
    }

    if (game->ghost.pos.y > game->pacman.pos.y) {
        game->ghost.pos.y--;
    } else if (game->ghost.pos.y < game->pacman.pos.y) {
        game->ghost.pos.y++;
    }
}

int main() {
    Game game;

    // Initialize ncurses
    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    timeout(100); // Non-blocking input

    initializeGame(&game);

    while (1) {
        renderGame(&game);

        int ch = getch();
        switch (ch) {
            case 'w':
                updatePacman(&game, game.pacman.pos.x, game.pacman.pos.y - 1);
                break;
            case 's':
                updatePacman(&game, game.pacman.pos.x, game.pacman.pos.y + 1);
                break;
            case 'a':
                updatePacman(&game, game.pacman.pos.x - 1, game.pacman.pos.y);
                break;
            case 'd':
                updatePacman(&game, game.pacman.pos.x + 1, game.pacman.pos.y);
                break;
            case 'q':
                endwin();
                exit(0);
        }

        moveGhost(&game);
        // Check for game over
        if (game.pacman.pos.x == game.ghost.pos.x && game.pacman.pos.y == game.ghost.pos.y) {
            mvprintw(HEIGHT, 0, "Game Over! Final Score: %d", game.score);
            refresh();
            sleep(2);
            break;
        }
    }

    endwin();
    return 0;
}