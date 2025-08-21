//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: scientific
#include <ncurses.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define MAX_ALIENS 10

typedef struct {
    int x;
    int y;
    int exists;
} Alien;

typedef struct {
    int x;
    int y;
} Player;

void initGame(Player *player, Alien aliens[], int *score);
void draw(Player player, Alien aliens[], int score);
void input(Player *player);
void logic(Alien aliens[], Player player, int *score);
void cleanup();

int main() {
    Player player;
    Alien aliens[MAX_ALIENS];
    int score = 0;

    initGame(&player, aliens, &score);

    while (1) {
        input(&player);
        logic(aliens, player, &score);
        draw(player, aliens, score);
        if (score >= 100) {
            printw("You Win! Final Score: %d\n", score);
            break;
        }
        usleep(50000); // Game speed
    }

    cleanup();
    return 0;
}

void initGame(Player *player, Alien aliens[], int *score) {
    initscr();
    noecho();
    curs_set(FALSE);
    keypad(stdscr, TRUE);
    timeout(100); // Non-blocking input

    player->x = WIDTH / 2;
    player->y = HEIGHT - 1;

    *score = 0;

    srand(time(NULL));
    for (int i = 0; i < MAX_ALIENS; i++) {
        aliens[i].x = rand() % WIDTH;
        aliens[i].y = i;
        aliens[i].exists = 1;
    }
}

void draw(Player player, Alien aliens[], int score) {
    clear();
    mvprintw(player.y, player.x, " A ");

    for (int i = 0; i < MAX_ALIENS; i++) {
        if (aliens[i].exists) {
            mvprintw(aliens[i].y, aliens[i].x, " M ");
        }
    }

    mvprintw(HEIGHT, 0, "Score: %d", score);
    refresh();
}

void input(Player *player) {
    int ch = getch();
    switch (ch) {
        case KEY_LEFT:
            if (player->x > 0) player->x--;
            break;
        case KEY_RIGHT:
            if (player->x < WIDTH) player->x++;
            break;
        case 'q':
            endwin();
            exit(0);
    }
}

void logic(Alien aliens[], Player player, int *score) {
    for (int i = 0; i < MAX_ALIENS; i++) {
        if (aliens[i].exists) {
            // Move aliens down
            aliens[i].y++;
            if (aliens[i].y >= HEIGHT) {
                aliens[i].exists = 0; // Alien exits the screen
            }

            // Check for collision
            if (aliens[i].y == player.y && aliens[i].x == player.x) {
                printw("Game Over!\n");
                endwin();
                exit(0);
            }
        }
    }

    // Randomly create a new alien
    if (rand() % 10 < 3) { // 30% chance
        for (int i = 0; i < MAX_ALIENS; i++) {
            if (!aliens[i].exists) {
                aliens[i].x = rand() % WIDTH;
                aliens[i].y = 0;
                aliens[i].exists = 1;
                break;
            }
        }
    }

    // Increase score for every alien that exits
    for (int i = 0; i < MAX_ALIENS; i++) {
        if (aliens[i].exists && aliens[i].y >= HEIGHT) {
            (*score)++;
        }
    }
}

void cleanup() {
    endwin();
}