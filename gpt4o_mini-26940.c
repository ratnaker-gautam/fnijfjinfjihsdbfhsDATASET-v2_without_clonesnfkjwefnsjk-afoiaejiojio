//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20
#define MAX_ENEMIES 10

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position position;
    int alive;
} Enemy;

typedef struct {
    Position position;
} Knight;

void init_game(Knight *knight, Enemy enemies[], int *enemy_count);
void draw_game(Knight knight, Enemy enemies[], int enemy_count);
void move_knight(Knight *knight);
void shoot(Enemy enemies[], int enemy_count);
void update_enemies(Enemy enemies[], int enemy_count);

int kbhit(void);
int getch(void);
void clear_screen(void);
void gotoxy(int x, int y);

int main() {
    Knight knight;
    Enemy enemies[MAX_ENEMIES];
    int enemy_count = 0;

    init_game(&knight, enemies, &enemy_count);

    while (1) {
        clear_screen();
        draw_game(knight, enemies, enemy_count);
        move_knight(&knight);
        if (kbhit()) {
            int ch = getch();
            if (ch == ' ') {
                shoot(enemies, enemy_count);
            }
            if (ch == 'q') break;  // Quit game
        }
        update_enemies(enemies, enemy_count);
        usleep(100000);  // Control game speed
    }
    
    return 0;
}

void init_game(Knight *knight, Enemy enemies[], int *enemy_count) {
    knight->position.x = WIDTH / 2;
    knight->position.y = HEIGHT - 1;

    *enemy_count = MAX_ENEMIES;
    for (int i = 0; i < *enemy_count; i++) {
        enemies[i].alive = 1;
        enemies[i].position.x = (i * 4) + 2;  // Spread enemies across the width
        enemies[i].position.y = 1;             // Start at the top
    }
}

void draw_game(Knight knight, Enemy enemies[], int enemy_count) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == knight.position.x && y == knight.position.y) {
                printf("K");  // Draw knight
            } else {
                int enemy_found = 0;
                for (int i = 0; i < enemy_count; i++) {
                    if (enemies[i].alive && enemies[i].position.x == x && enemies[i].position.y == y) {
                        printf("E");  // Draw enemy
                        enemy_found = 1;
                        break;
                    }
                }
                if (!enemy_found) {
                    printf(".");  // Empty space
                }
            }
        }
        printf("\n");
    }
}

void move_knight(Knight *knight) {
    if (kbhit()) {
        int ch = getch();
        if (ch == 'a' && knight->position.x > 0) {
            knight->position.x--;  // Move left
        } else if (ch == 'd' && knight->position.x < WIDTH - 1) {
            knight->position.x++;  // Move right
        }
    }
}

void shoot(Enemy enemies[], int enemy_count) {
    for (int i = 0; i < enemy_count; i++) {
        if (enemies[i].alive) {
            enemies[i].alive = 0;  // Mark enemy as dead
            break;
        }
    }
}

void update_enemies(Enemy enemies[], int enemy_count) {
    for (int i = 0; i < enemy_count; i++) {
        if (enemies[i].alive) {
            enemies[i].position.y++;  // Move enemies down
            if (enemies[i].position.y >= HEIGHT) {
                enemies[i].alive = 0;  // Remove enemy if it reaches the bottom
            }
        }
    }
}

int kbhit(void) {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);  // Disable canonical mode and echo
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;  // There is a key pressed
    }
    return 0;  // No key pressed
}

int getch(void) {
    return getchar();
}

void clear_screen(void) {
    printf("\033[H\033[J");  // ANSI escape code to clear screen
}