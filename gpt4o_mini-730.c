//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ncurses.h>

#define WIDTH 30
#define HEIGHT 15
#define MAX_ENEMIES 5

typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y;
    int alive;
} Enemy;

void init();
void endGame();
void draw(Player player, Enemy enemies[], int score);
void update(Enemy enemies[]);
void input(Player *player);
int checkCollision(Player player, Enemy enemies[]);

int main() {
    init();

    Player player = { WIDTH / 2, HEIGHT - 1 };
    Enemy enemies[MAX_ENEMIES];
    int score = 0;

    // Initialize enemies
    for (int i = 0; i < MAX_ENEMIES; i++) {
        enemies[i].x = i * 5 + 2;
        enemies[i].y = 1;
        enemies[i].alive = 1;
    }

    while (1) {
        clear();
        draw(player, enemies, score);
        input(&player);
        update(enemies);
        score += checkCollision(player, enemies);
        refresh();
        usleep(50000); // Control the game speed
    }

    endGame();
    return 0;
}

void init() {
    initscr();              // Start curses mode
    noecho();               // Do not echo pressed keys
    cbreak();              // Disable line buffering
    curs_set(0);           // Hide the cursor
    timeout(0);            // Non-blocking input
}

void endGame() {
    endwin();              // End curses mode
    printf("Game Over! Thanks for playing!\n");
}

void draw(Player player, Enemy enemies[], int score) {
    mvprintw(0, 0, "Score: %d", score);
    mvprintw(player.y, player.x, "^"); // Draw player

    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (enemies[i].alive) {
            mvprintw(enemies[i].y, enemies[i].x, "V"); // Draw enemy
        }
    }
}

void input(Player *player) {
    int ch = getch();
    switch (ch) {
        case 'a': 
            if (player->x > 0) player->x -= 1; // Move left
            break;
        case 'd': 
            if (player->x < WIDTH - 1) player->x += 1; // Move right
            break;
        case 'q': 
            endGame(); // Quit game
            break;
        default:
            break; // Do nothing
    }
}

void update(Enemy enemies[]) {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (enemies[i].alive) {
            enemies[i].y += 1; // Move down
            if (enemies[i].y >= HEIGHT) {
                enemies[i].alive = 0; // Mark dead if out of bounds
            }
        }
    }
}

int checkCollision(Player player, Enemy enemies[]) {
    int score = 0;
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (enemies[i].alive && enemies[i].y == player.y - 1 && (enemies[i].x >= player.x - 1 && enemies[i].x <= player.x + 1)) {
            enemies[i].alive = 0; // Mark enemy as hit
            score += 10; // Increment score
        }
    }
    return score; 
}