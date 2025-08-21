//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: asynchronous
#include <ncurses.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define NUM_ALIENS 5

typedef struct {
    int x, y;
    bool alive;
} Alien;

typedef struct {
    int x, y;
} Player;

Player player;
Alien aliens[NUM_ALIENS];
int bullets[HEIGHT][WIDTH]; // Array to track bullets
int score = 0;

void init() {
    initscr();
    noecho();
    cbreak();
    curs_set(0);
    keypad(stdscr, TRUE);
    timeout(100); // Non-blocking input
    srand(time(NULL));

    // Initialize player position
    player.x = WIDTH / 2;
    player.y = HEIGHT - 2;

    // Initialize aliens
    for (int i = 0; i < NUM_ALIENS; i++) {
        aliens[i].x = i * 7 + 1; // Spread out in the X direction
        aliens[i].y = 1;          // They all start at the same Y position
        aliens[i].alive = true;
    }
}

void draw() {
    clear();
    mvprintw(player.y, player.x, "A"); // Draw player

    // Draw aliens
    for (int i = 0; i < NUM_ALIENS; i++) {
        if (aliens[i].alive) {
            mvprintw(aliens[i].y, aliens[i].x, "X");
        }
    }

    // Draw bullets
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (bullets[y][x] > 0) {
                mvprintw(y, x, "|");
            }
        }
    }

    mvprintw(HEIGHT, 0, "Score: %d", score);
    refresh();
}

void update() {
    for (int i = 0; i < NUM_ALIENS; i++) {
        if (aliens[i].alive) {
            // Move aliens down by 1 unit if they haven’t been hit
            if (rand() % 10 < 2) {
                aliens[i].y++;
            }
        }
    }

    // Move bullets
    for (int y = HEIGHT - 1; y >= 0; y--) {
        for (int x = 0; x < WIDTH; x++) {
            if (bullets[y][x] > 0) {
                bullets[y][x]--;
                if (y > 0) bullets[y - 1][x] = 1; // Move bullet up
                bullets[y][x] = 0;  // Clear old position
            }
        }
    }
}

void shoot() {
    for (int i = HEIGHT - 1; i >= 0; i--) {
        if (bullets[i][player.x] == 0) {
            bullets[i][player.x] = 1; // Mark bullet position
            break; // Exit after adding bullet
        }
    }
}

void checkCollisions() {
    for (int i = 0; i < NUM_ALIENS; i++) {
        if (aliens[i].alive) {
            for (int y = 0; y < HEIGHT; y++) {
                if (bullets[y][aliens[i].x] > 0 && y <= aliens[i].y) {
                    aliens[i].alive = false;
                    bullets[y][aliens[i].x] = 0; // Clear bullet
                    score += 10; // Increase score
                }
            }
        }
    }
}

int main() {
    init();

    while (true) {
        draw();
        update();
        checkCollisions();

        int input = getch();
        switch (input) {
            case 'a': // Move left
                if (player.x > 0) player.x--;
                break;
            case 'd': // Move right
                if (player.x < WIDTH - 1) player.x++;
                break;
            case ' ': // Shoot
                shoot();
                break;
            case 'q': // Quit
                endwin();
                exit(0);
        }

        usleep(100000); // Sleep for a while
    }

    endwin();
    return 0;
}