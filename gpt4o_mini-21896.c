//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 20
#define PLAYER_SYMBOL 'A'
#define ALIEN_SYMBOL 'X'
#define BULLET_SYMBOL '^'
#define MAX_ALIENS 5

typedef struct {
    int x, y;
} Position;

Position player;
Position aliens[MAX_ALIENS];
int alien_count = 0;
int score = 0;

void init_game() {
    initscr(); // Start curses mode
    curs_set(0); // Hide cursor
    noecho(); // Don't echo input
    cbreak(); // Disable line buffering
    keypad(stdscr, TRUE); // Enable arrow keys
    srand(time(NULL));

    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;
    
    for (int i = 0; i < MAX_ALIENS; i++) {
        aliens[i].x = rand() % WIDTH;
        aliens[i].y = rand() % (HEIGHT / 2);
        if (alien_count < 3) {
            alien_count++;
        }
    }
}

void draw() {
    clear();
    mvprintw(player.y, player.x, "%c", PLAYER_SYMBOL);
    
    for (int i = 0; i < alien_count; i++) {
        mvprintw(aliens[i].y, aliens[i].x, "%c", ALIEN_SYMBOL);
    }
    
    mvprintw(HEIGHT, 0, "Score: %d", score);
    refresh();
}

void move_player(int direction) {
    if (direction == KEY_LEFT && player.x > 0) {
        player.x--;
    } else if (direction == KEY_RIGHT && player.x < WIDTH - 1) {
        player.x++;
    }
}

void move_aliens() {
    for (int i = 0; i < alien_count; i++) {
        if (rand() % 2 == 0) {
            if (aliens[i].x < WIDTH - 1) {
                aliens[i].x++;
            }
        } else {
            if (aliens[i].x > 0) {
                aliens[i].x--;
            }
        }
    }
}

void shoot_bullet(Position bullet) {
    for (int i = bullet.y; i >= 0; i--) {
        mvprintw(i, bullet.x, "%c", BULLET_SYMBOL);
        refresh();
        usleep(50000);
        mvprintw(i, bullet.x, " "); // Clear bullet
        if (check_hit(bullet)) break;
    }
}

int check_hit(Position bullet) {
    for (int i = 0; i < alien_count; i++) {
        if (bullet.x == aliens[i].x && bullet.y == aliens[i].y) {
            aliens[i] = aliens[alien_count - 1]; // Replace with last alien
            alien_count--; // Decrease alien count
            score++; // Increase score
            return 1;
        }
    }
    return 0;
}

int main() {
    init_game();
    int ch;
    
    while (1) {
        draw();
        
        ch = getch();
        switch (ch) {
            case KEY_LEFT:
            case KEY_RIGHT:
                move_player(ch);
                break;
            case ' ':
                {
                    Position bullet = {player.x, player.y - 1};
                    shoot_bullet(bullet);
                }
                break;
            case 'q':
                goto end_game;
        }

        move_aliens();
        usleep(100000); // Slow down game loop
    }

end_game:
    endwin(); // End curses mode
    printf("Game Over! Your final score: %d\n", score);
    return 0;
}