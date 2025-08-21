//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: happy
#include <ncurses.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 30
#define HEIGHT 20
#define NUM_ENEMIES 5

typedef struct {
    int x, y;
} Enemy;

typedef struct {
    int x, y;
} Player;

void draw_boundary() {
    for (int i = 0; i < WIDTH; i++) {
        mvprintw(0, i, "#");
        mvprintw(HEIGHT, i, "#");
    }
    for (int i = 0; i < HEIGHT; i++) {
        mvprintw(i, 0, "#");
        mvprintw(i, WIDTH - 1, "#");
    }
}

void update_enemies(Enemy enemies[], int *enemy_count, int *enemy_direction) {
    for (int i = 0; i < *enemy_count; i++) {
        enemies[i].x += *enemy_direction;
        if (enemies[i].x >= WIDTH - 2 || enemies[i].x <= 1) {
            *enemy_direction *= -1;
            for (int j = 0; j < *enemy_count; j++) {
                enemies[j].y++;
            }
        }
    }
}

void draw_player(Player player) {
    mvprintw(player.y, player.x, "^^");
}

void draw_enemies(Enemy enemies[], int enemy_count) {
    for (int i = 0; i < enemy_count; i++) {
        mvprintw(enemies[i].y, enemies[i].x, "XX");
    }
}

int main() {
    Player player = {WIDTH / 2, HEIGHT - 1};
    Enemy enemies[NUM_ENEMIES];
    int enemy_count = NUM_ENEMIES;
    int enemy_direction = 1;

    for (int i = 0; i < enemy_count; i++) {
        enemies[i].x = i * 5 + 1;
        enemies[i].y = 1;
    }

    initscr();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(FALSE);
    timeout(100); // Non-blocking input
    draw_boundary();

    while (1) {
        clear();
        draw_boundary();
        draw_player(player);
        draw_enemies(enemies, enemy_count);
        refresh();

        int ch = getch();
        if (ch == KEY_LEFT && player.x > 1) player.x--;
        if (ch == KEY_RIGHT && player.x < WIDTH - 3) player.x++;
        if (ch == 'q') break;

        update_enemies(enemies, &enemy_count, &enemy_direction);

        // Check for game over condition
        for (int i = 0; i < enemy_count; i++) {
            if (enemies[i].y >= HEIGHT) {
                mvprintw(HEIGHT / 2, (WIDTH / 2) - 5, "Game Over");
                refresh();
                sleep(2);
                goto end; // break out of the loop after game over
            }
        }
    }

end:
    endwin();
    return 0;
}