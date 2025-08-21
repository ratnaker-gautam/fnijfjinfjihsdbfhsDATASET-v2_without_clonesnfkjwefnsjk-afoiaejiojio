//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: genius
#include <ncurses.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define MAX_INVADERS 10

typedef struct {
    int x, y;
    int alive;
} Invader;

typedef struct {
    int x, y;
} Player;

void draw_borders() {
    for (int i = 0; i <= WIDTH; i++) {
        mvprintw(0, i, "#");
        mvprintw(HEIGHT + 1, i, "#");
    }
    for (int i = 0; i <= HEIGHT + 1; i++) {
        mvprintw(i, 0, "#");
        mvprintw(i, WIDTH, "#");
    }
}

void draw_invaders(Invader invaders[], int count) {
    for (int i = 0; i < count; i++) {
        if (invaders[i].alive) {
            mvprintw(invaders[i].y, invaders[i].x, "V");
        }
    }
}

void draw_player(Player player) {
    mvprintw(player.y, player.x, "A");
}

void initialize_invaders(Invader invaders[], int count) {
    for (int i = 0; i < count; i++) {
        invaders[i].x = rand() % (WIDTH - 2) + 1;
        invaders[i].y = rand() % (HEIGHT / 2) + 1;
        invaders[i].alive = 1;
    }
}

int main() {
    srand(time(NULL));
    initscr();
    noecho();
    cbreak();
    curs_set(0);
    keypad(stdscr, TRUE);
    timeout(100);

    Player player = { WIDTH / 2, HEIGHT - 1 };
    Invader invaders[MAX_INVADERS];
    int invader_count = MAX_INVADERS;
    
    initialize_invaders(invaders, invader_count);
    
    int ch;
    while (1) {
        clear();
        draw_borders();
        draw_invaders(invaders, invader_count);
        draw_player(player);
        
        if ((ch = getch()) != ERR) {
            if (ch == KEY_LEFT && player.x > 1) {
                player.x--;
            }
            else if (ch == KEY_RIGHT && player.x < WIDTH - 2) {
                player.x++;
            }
            else if (ch == 'q') {
                break;
            }
        }
        
        for (int i = 0; i < invader_count; i++) {
            if (invaders[i].alive) {
                if (invaders[i].y < HEIGHT) {
                    invaders[i].y++;
                } else {
                    invaders[i].alive = 0; // Invader reached the ground
                }
            }
        }

        refresh();
    }
    
    endwin();
    return 0;
}