//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <signal.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define NUM_ENEMIES 5

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    int alive;
} Enemy;

typedef struct {
    Position pos;
    int alive;
} Player;

Player player;
Enemy enemies[NUM_ENEMIES];
int score = 0;
int running = 1;

void init_game() {
    player.pos.x = WIDTH / 2;
    player.pos.y = HEIGHT - 1;
    player.alive = 1;

    for (int i = 0; i < NUM_ENEMIES; i++) {
        enemies[i].pos.x = rand() % WIDTH;
        enemies[i].pos.y = rand() % (HEIGHT - 1);
        enemies[i].alive = 1;
    }
}

void draw() {
    system("clear");
    for (int i = 0; i < WIDTH + 2; i++) printf("#");
    printf("\n");

    for (int i = 0; i < HEIGHT; i++) {
        printf("#");
        for (int j = 0; j < WIDTH; j++) {
            if (player.alive && player.pos.x == j && player.pos.y == i) {
                printf("P");
            } else {
                int enemy_found = 0;
                for (int k = 0; k < NUM_ENEMIES; k++) {
                    if (enemies[k].alive && enemies[k].pos.x == j && enemies[k].pos.y == i) {
                        printf("E");
                        enemy_found = 1;
                    }
                }
                if (!enemy_found) {
                    printf(" ");
                }
            }
        }
        printf("#\n");
    }

    for (int i = 0; i < WIDTH + 2; i++) printf("#");
    printf("\nScore: %d\n", score);
}

int kbhit(void) {
    struct termios oldt, newt;
    int ch;
    int oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void update_positions(char input) {
    if (input == 'a' && player.pos.x > 0) {
        player.pos.x--;
    }
    if (input == 'd' && player.pos.x < WIDTH - 1) {
        player.pos.x++;
    }
}

void enemy_move() {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (enemies[i].alive) {
            enemies[i].pos.y++;
            if (enemies[i].pos.y >= HEIGHT) {
                enemies[i].alive = 0; // Enemy is out of bounds
            }
            // Check for collision between player and enemy
            if (player.alive && 
                player.pos.x == enemies[i].pos.x && 
                player.pos.y == enemies[i].pos.y) {
                player.alive = 0; // Player hit
            }
        }
    }
}

void shoot() {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (enemies[i].alive && enemies[i].pos.y == player.pos.y - 1 && enemies[i].pos.x == player.pos.x) {
            enemies[i].alive = 0; // Hit enemy
            score++;
        }
    }
}

int main() {
    srand(time(NULL));
    init_game();

    while (running) {
        draw();
        if (kbhit()) {
            char input = getchar();
            if (input == 'q') {
                running = 0; // Quit game
            }
            update_positions(input);
            if (input == ' ') {
                shoot(); // Shoot
            }
        }

        enemy_move();
        usleep(200000); // Adjust game speed
    }

    printf("Game Over! Your score: %d\n", score);
    return 0;
}