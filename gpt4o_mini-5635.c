//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: realistic
#include <ncurses.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 30
#define HEIGHT 20
#define NUM_ENEMIES 10

typedef struct {
    int x, y;
    int alive;
} Enemy;

typedef struct {
    int x, y;
    int alive;
} Player;

void init_game(Player *player, Enemy enemies[], int num_enemies) {
    player->x = WIDTH / 2;
    player->y = HEIGHT - 1;
    player->alive = 1;

    for (int i = 0; i < num_enemies; i++) {
        enemies[i].x = rand() % WIDTH;
        enemies[i].y = i + 1; // Enemies start from the second row
        enemies[i].alive = 1;
    }
}

void draw(Player player, Enemy enemies[], int num_enemies) {
    clear();
    mvprintw(player.y, player.x, "A"); // Draw player

    for (int i = 0; i < num_enemies; i++) {
        if (enemies[i].alive) {
            mvprintw(enemies[i].y, enemies[i].x, "M"); // Draw enemy
        }
    }

    refresh();
}

void move_player(Player *player, int direction) {
    player->x += direction;
    if (player->x < 0) player->x = 0;
    if (player->x >= WIDTH) player->x = WIDTH - 1;
}

void shoot(int bullets[], int *bullet_count) {
    bullets[*bullet_count] = WIDTH / 2; // Start from middle of the screen
    (*bullet_count)++;
}

void update_bullets(int bullets[], int *bullet_count, Enemy enemies[], int num_enemies) {
    for (int i = 0; i < *bullet_count; i++) {
        if (bullets[i] >= 0) {
            bullets[i]--; // Move bullet up
            if (bullets[i] < 0) bullets[i] = -1; // Mark bullet as out of bounds

            for (int j = 0; j < num_enemies; j++) {
                if (enemies[j].alive && enemies[j].y == bullets[i] && enemies[j].x == bullets[i]) {
                    enemies[j].alive = 0; // Enemy hit
                    bullets[i] = -1; // Remove bullet
                    break;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    initscr(); // Start ncurses mode
    cbreak(); // Disable line buffering
    noecho(); // Don't echo input characters
    keypad(stdscr, TRUE); // Enable F1, F2, etc.. as special keys
    nodelay(stdscr, TRUE); // Don't block on getch()

    Player player;
    Enemy enemies[NUM_ENEMIES];
    init_game(&player, enemies, NUM_ENEMIES);

    int bullets[100] = {0}; // Array for bullets
    int bullet_count = 0;

    while (player.alive) {
        draw(player, enemies, NUM_ENEMIES);
        int ch = getch();

        switch (ch) {
            case KEY_LEFT:
                move_player(&player, -1);
                break; 
            case KEY_RIGHT:
                move_player(&player, 1);
                break;
            case ' ': // Space bar for shooting
                shoot(bullets, &bullet_count);
                break;
            case 'q': // Quit the game
                player.alive = 0;
                break;
        }

        update_bullets(bullets, &bullet_count, enemies, NUM_ENEMIES);
        usleep(100000); // Delay to control game speed
    }

    endwin(); // End ncurses mode
    return 0;
}