//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: dynamic
#include <ncurses.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 30
#define HEIGHT 20
#define MAX_ALIENS 10

typedef struct {
    int x, y;
    int alive;
} Alien;

typedef struct {
    int x, y;
    int alive;
} Bullet;

void draw_borders() {
    for(int i = 0; i <= WIDTH; i++) {
        mvprintw(0, i, "#");
        mvprintw(HEIGHT, i, "#");
    }
    for(int i = 0; i <= HEIGHT; i++) {
        mvprintw(i, 0, "#");
        mvprintw(i, WIDTH, "#");
    }
}

void initialize_aliens(Alien aliens[]) {
    for(int i = 0; i < MAX_ALIENS; i++) {
        aliens[i].x = rand() % (WIDTH - 2) + 1;
        aliens[i].y = rand() % (HEIGHT / 2) + 1;
        aliens[i].alive = 1;
    }
}

void draw_aliens(Alien aliens[]) {
    for(int i = 0; i < MAX_ALIENS; i++) {
        if (aliens[i].alive) {
            mvprintw(aliens[i].y, aliens[i].x, "A");
        }
    }
}

void shoot_bullet(Bullet *bullet, int player_x, int player_y) {
    bullet->x = player_x;
    bullet->y = player_y - 1;
    bullet->alive = 1;
}

void update_bullet(Bullet *bullet) {
    if (bullet->alive) {
        mvprintw(bullet->y, bullet->x, " ");
        bullet->y--;
        if (bullet->y <= 0) bullet->alive = 0;
    }
}

void check_bullet_collision(Bullet *bullet, Alien aliens[]) {
    if (bullet->alive) {
        for (int i = 0; i < MAX_ALIENS; i++) {
            if (aliens[i].alive && bullet->x == aliens[i].x && bullet->y == aliens[i].y) {
                aliens[i].alive = 0;
                bullet->alive = 0;
            }
        }
    }
}

void game_loop() {
    Alien aliens[MAX_ALIENS];
    Bullet bullet = {0, 0, 0};
    int player_x = WIDTH / 2;
    int player_y = HEIGHT - 1;
    int ch;

    initialize_aliens(aliens);
    draw_borders();

    while(1) {
        clear();
        draw_borders();
        draw_aliens(aliens);
        mvprintw(player_y, player_x, "P");
        
        if (bullet.alive) {
            mvprintw(bullet.y, bullet.x, "|");
        }

        refresh();
        ch = getch();

        if (ch == 'q') break;
        if (ch == KEY_LEFT && player_x > 1) player_x--;
        if (ch == KEY_RIGHT && player_x < WIDTH - 1) player_x++;
        if (ch == ' ') shoot_bullet(&bullet, player_x, player_y);

        update_bullet(&bullet);
        check_bullet_collision(&bullet, aliens);
        
        usleep(30000); // Control the game speed
    }
}

int main() {
    srand(time(0));
    initscr();
    noecho();
    curs_set(FALSE);
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    
    game_loop();

    endwin();
    return 0;
}