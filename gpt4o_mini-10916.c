//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define MAX_ENEMIES 10

typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y;
    int alive;
} Enemy;

typedef struct {
    int x, y;
    int alive;
} Bullet;

Player player;
Enemy enemies[MAX_ENEMIES];
Bullet bullet;
int score = 0;

void initialize() {
    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;

    for (int i = 0; i < MAX_ENEMIES; i++) {
        enemies[i].x = i * 4 + 2;
        enemies[i].y = 1;
        enemies[i].alive = 1;
    }
    
    bullet.alive = 0;
}

void draw() {
    system("clear");
    
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y == player.y && x == player.x) 
                printf("^");
            else if (bullet.alive && y == bullet.y && x == bullet.x)
                printf("|");
            else {
                int enemy_found = 0;
                for (int i = 0; i < MAX_ENEMIES; i++) {
                    if (enemies[i].alive && enemies[i].y == y && enemies[i].x == x) {
                        printf("X");
                        enemy_found = 1;
                        break;
                    }
                }
                if (!enemy_found) 
                    printf(" ");
            }
        }
        printf("\n");
    }
    
    printf("Score: %d\n", score);
}

void move_player(int direction) {
    if (direction == -1 && player.x > 0) 
        player.x--;
    if (direction == 1 && player.x < WIDTH - 1) 
        player.x++;
}

void fire_bullet() {
    if (!bullet.alive) {
        bullet.x = player.x;
        bullet.y = player.y - 1;
        bullet.alive = 1;
    }
}

void update_bullet() {
    if (bullet.alive) {
        bullet.y--;
        if (bullet.y < 0) {
            bullet.alive = 0;
        }
    }
}

void update_enemies() {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (enemies[i].alive) {
            if (bullet.alive && bullet.x == enemies[i].x && bullet.y == enemies[i].y) {
                enemies[i].alive = 0;
                bullet.alive = 0;
                score += 10;
            }
            if (enemies[i].y < HEIGHT - 1) 
                enemies[i].y++;
            else
                enemies[i].alive = 0; // Mark as dead if reached the bottom
        }
    }
}

int kbhit() {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    
    if (ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

int get_input() {
    if (kbhit()) {
        int ch = getchar();
        if (ch == 'a') return -1; // Move left
        if (ch == 'd') return 1;  // Move right
        if (ch == ' ') {
            fire_bullet();
            return 0;
        }
        if (ch == 'q') {
            exit(0);
        }
    }
    return 0;
}

int main() {
    initialize();
    
    while (1) {
        draw();
        int input = get_input();
        move_player(input);
        update_bullet();
        update_enemies();
        usleep(100000); // Delay for game speed
    }
    
    return 0;
}