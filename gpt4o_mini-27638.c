//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20
#define NUM_ENEMIES 5
#define ENEMY 'E'
#define PLAYER 'P'
#define BULLET '^'
#define EMPTY ' '

typedef struct {
    int x, y;
} Entity;

Entity player;
Entity enemies[NUM_ENEMIES];
char grid[HEIGHT][WIDTH];

void initialize_game() {
    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;
    for (int i = 0; i < NUM_ENEMIES; i++) {
        enemies[i].x = i * (WIDTH / NUM_ENEMIES);
        enemies[i].y = 0;
    }
}

void draw_grid() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = EMPTY;
        }
    }
    
    grid[player.y][player.x] = PLAYER;

    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (enemies[i].y < HEIGHT) {
            grid[enemies[i].y][enemies[i].x] = ENEMY;
        }
    }
    
    for (int i = 0; i < HEIGHT; i++) {
        printf("%.*s\n", WIDTH, grid[i]);
    }
}

void move_enemies() {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        enemies[i].y++;
        if (enemies[i].y >= HEIGHT) {
            enemies[i].y = 0;
            enemies[i].x = rand() % WIDTH; // Reset enemy to a new position at the top
        }
    }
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

void process_input() {
    if (kbhit()) {
        char c = getchar();
        if (c == 'a' && player.x > 0) {
            player.x--;
        } else if (c == 'd' && player.x < WIDTH - 1) {
            player.x++;
        }
    }
}

void game_loop() {
    while (1) {
        draw_grid();
        process_input();
        move_enemies();
        usleep(200000); // Control the speed of the game
    }
}

int main() {
    srand(time(NULL));
    initialize_game();
    game_loop();
    return 0;
}