//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>

#define WIDTH 30
#define HEIGHT 20
#define MAX_ENEMIES 10

typedef struct {
    int x, y;
    int alive;
} Player;

typedef struct {
    int x, y;
    int alive;
} Enemy;

Player player;
Enemy enemies[MAX_ENEMIES];

void initialize_game() {
    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;
    player.alive = 1;

    for (int i = 0; i < MAX_ENEMIES; i++) {
        enemies[i].x = rand() % WIDTH;
        enemies[i].y = i;
        enemies[i].alive = 1;
    }
}

void draw() {
    system("clear");
    
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == player.y && j == player.x) {
                putchar('A'); // Player symbol
            } else {
                int enemy_found = 0;
                for (int k = 0; k < MAX_ENEMIES; k++) {
                    if (enemies[k].alive && enemies[k].x == j && enemies[k].y == i) {
                        putchar('V'); // Enemy symbol
                        enemy_found = 1;
                        break;
                    }
                }
                if (!enemy_found) {
                    putchar('.');
                }
            }
        }
        putchar('\n');
    }
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    int c = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(c != EOF) {
        ungetc(c, stdin);
        return 1;
    }
    return 0;
}

void process_input() {
    if (kbhit()) {
        char c = getchar();
        if (c == 'a' && player.x > 0) {
            player.x--;
        } else if (c == 'd' && player.x < WIDTH - 1) {
            player.x++;
        } else if (c == 'q') {
            player.alive = 0; // Quit
        }
    }
}

void update_enemies() {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (enemies[i].alive) {
            enemies[i].y++;
            if (enemies[i].y >= HEIGHT) {
                enemies[i].alive = 0; // Remove enemy if it goes out of bounds
            }
        }
    }
}

void check_collisions() {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (enemies[i].alive && enemies[i].x == player.x && enemies[i].y == player.y) {
            player.alive = 0; // Player hit
        }
    }
}

void clean_up() {
    printf("Game Over. Thanks for playing!\n");
}

int main() {
    srand(time(0));
    initialize_game();

    while (player.alive) {
        draw();
        process_input();
        update_enemies();
        check_collisions();
        usleep(100000); // Control game speed
    }

    clean_up();
    return 0;
}