//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <signal.h>

#define WIDTH 30
#define HEIGHT 20
#define MAX_ENEMIES 5

char grid[HEIGHT][WIDTH];

typedef struct {
    int x;
    int y;
} Player;

typedef struct {
    int x;
    int y;
} Enemy;

Player player;
Enemy enemies[MAX_ENEMIES];
int running = 1;

void init_game();
void draw();
void update();
void handle_input();
int kbhit();
void cleanup();
void game_loop();

void init_game() {
    player.x = WIDTH / 2;
    player.y = HEIGHT - 1; // Player is at the bottom
    for (int i = 0; i < MAX_ENEMIES; i++) {
        enemies[i].x = rand() % WIDTH; 
        enemies[i].y = i; // Stack them at the top
    }
}

void draw() {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y == player.y && x == player.x) {
                printf("P"); // Player
            } else {
                int is_enemy = 0;
                for (int i = 0; i < MAX_ENEMIES; i++) {
                    if (enemies[i].y == y && enemies[i].x == x) {
                        printf("E"); // Enemy
                        is_enemy = 1;
                        break;
                    }
                }
                if (!is_enemy) {
                    printf(".");
                }
            }
        }
        printf("\n");
    }
}

void update() {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (enemies[i].y < HEIGHT - 1) {
            enemies[i].y++; // Move enemies down
        } else {
            running = 0; // Game over if an enemy reaches the bottom
        }
    }
}

void handle_input() {
    if (kbhit()) {
        char ch = getchar();
        if (ch == 'a' && player.x > 0) {
            player.x--; // Move player left
        } else if (ch == 'd' && player.x < WIDTH - 1) {
            player.x++; // Move player right
        } else if (ch == 'q') {
            running = 0; // Quit game
        }
    }
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void cleanup() {
    system("clear");
    printf("Game Over!\n");
    exit(0);
}

void game_loop() {
    if (running) {
        handle_input();
        update();
        draw();
        usleep(200000); // Sleep for 200 milliseconds
        game_loop(); // Recursive call to the game loop
    } else {
        cleanup();
    }
}

int main() {
    srand(time(NULL));
    init_game();
    game_loop();
    return 0;
}