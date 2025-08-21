//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define NUM_ENEMIES 5
#define PLAYER_SYMBOL '^'
#define ENEMY_SYMBOL 'W'
#define BULLET_SYMBOL '|'
#define EMPTY ' '

typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y;
} Enemy;

typedef struct {
    int x, y;
    int active;
} Bullet;

Player player;
Enemy enemies[NUM_ENEMIES];
Bullet bullet;

void init_game();
void draw();
void input();
void update();
void fire_bullet();
int kbhit();
char getch();
void reset_bullet();
void update_enemy_positions();
void check_collisions();
void game_over();

int main() {
    init_game();

    while (1) {
        draw();
        input();
        update();
        check_collisions();
        usleep(100000); // Sleep for 100 milliseconds
    }

    return 0;
}

void init_game() {
    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;
    bullet.active = 0;

    for (int i = 0; i < NUM_ENEMIES; i++) {
        enemies[i].x = rand() % WIDTH;
        enemies[i].y = rand() % (HEIGHT / 2);
    }
}

void draw() {
    system("clear"); // Clear the console (Linux)
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == player.x && y == player.y) {
                putchar(PLAYER_SYMBOL);
            } else if (bullet.active && x == bullet.x && y == bullet.y) {
                putchar(BULLET_SYMBOL);
            } else {
                int enemy_found = 0;
                for (int i = 0; i < NUM_ENEMIES; i++) {
                    if (x == enemies[i].x && y == enemies[i].y) {
                        putchar(ENEMY_SYMBOL);
                        enemy_found = 1;
                        break;
                    }
                }
                if (!enemy_found) putchar(EMPTY);
            }
        }
        putchar('\n');
    }
    printf("Controls: A (left), D (right), SPACE (shoot), Q (quit)\n");
}

void input() {
    if (kbhit()) {
        char ch = getch();
        if (ch == 'a') player.x = (player.x > 0) ? player.x - 1 : 0;
        else if (ch == 'd') player.x = (player.x < WIDTH - 1) ? player.x + 1 : WIDTH - 1;
        else if (ch == ' ') fire_bullet();
        else if (ch == 'q') exit(0);
    }
}

void update() {
    if (bullet.active) {
        bullet.y--;
        if (bullet.y < 0) reset_bullet();
    } else {
        reset_bullet();
    }
}

void fire_bullet() {
    if (!bullet.active) {
        bullet.x = player.x;
        bullet.y = player.y - 1;
        bullet.active = 1;
    }
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    char ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    if (read(STDIN_FILENO, &ch, 1) == 1) {
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        fcntl(STDIN_FILENO, F_SETFL, oldf);
        return ch;
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    return 0;
}

char getch() {
    char buf = 0;
    struct termios old = {0};
    if (tcgetattr(0, &old) < 0) perror ("tcsetattr()");
    old.c_lflag &= ~ICANON;
    old.c_lflag &= ~ECHO;
    old.c_cc[VMIN] = 1;
    old.c_cc[VTIME] = 0;
    tcsetattr(0, TCSANOW, &old);
    if (read(0, &buf, 1) < 0) perror ("read()");
    old.c_lflag |= ICANON;
    old.c_lflag |= ECHO;
    tcsetattr(0, TCSANOW, &old);
    return (buf);
}

void reset_bullet() {
    bullet.active = 0;
}

void check_collisions() {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (enemies[i].x == bullet.x && enemies[i].y == bullet.y) {
            enemies[i].x = rand() % WIDTH; // Respawn enemy
            enemies[i].y = rand() % (HEIGHT / 2);
            reset_bullet();
        }
    }
}

void game_over() {
    printf("Game Over!\n");
    exit(0);
}