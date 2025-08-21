//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define NUM_ALIENS 5

char screen[HEIGHT][WIDTH];

typedef struct {
    int x;
    int y;
} Player;

typedef struct {
    int x;
    int y;
    int exists;
} Alien;

void initScreen() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = ' ';
        }
    }
}

void drawScreen(Player *player, Alien aliens[]) {
    initScreen();
    
    screen[player->y][player->x] = '^';
    
    for (int i = 0; i < NUM_ALIENS; i++) {
        if (aliens[i].exists) {
            screen[aliens[i].y][aliens[i].x] = 'A';
        }
    }
    
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(screen[i][j]);
        }
        putchar('\n');
    }
}

void movePlayer(Player *player, int direction) {
    player->x += direction;
    if (player->x < 0) player->x = 0;
    if (player->x >= WIDTH) player->x = WIDTH - 1;
}

void initAliens(Alien aliens[]) {
    for (int i = 0; i < NUM_ALIENS; i++) {
        aliens[i].x = rand() % WIDTH;
        aliens[i].y = rand() % (HEIGHT / 2);
        aliens[i].exists = 1;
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

void updateAliens(Alien aliens[]) {
    for (int i = 0; i < NUM_ALIENS; i++) {
        if (aliens[i].exists) {
            if (aliens[i].y < HEIGHT - 1) {
                aliens[i].y++;
            } else {
                aliens[i].exists = 0; // Alien reached the bottom
            }
        }
    }
}

int main() {
    Player player = { WIDTH / 2, HEIGHT - 1 };
    Alien aliens[NUM_ALIENS];
    initAliens(aliens);
    char input;

    while (1) {
        drawScreen(&player, aliens);
        
        if (kbhit()) {
            input = getchar();
            if (input == 'a') movePlayer(&player, -1);
            if (input == 'd') movePlayer(&player, 1);
            if (input == 'q') break; // Quit the game
        }

        updateAliens(aliens);
        usleep(200000); // Control the speed of the game
    }

    printf("Game Over!\n");
    return 0;
}