//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 15
#define MAX_ALIENS 5

char screen[HEIGHT][WIDTH + 1];
int playerPos = WIDTH / 2;

struct Alien {
    int x, y;
    int alive;
};

struct Alien aliens[MAX_ALIENS];

void setup() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = ' ';
        }
        screen[i][WIDTH] = '\0';
    }
    for (int i = 0; i < MAX_ALIENS; i++) {
        aliens[i].alive = 0;
    }
}

void draw() {
    system("clear");  // Clear the console
    for (int i = 0; i < HEIGHT; i++) {
        printf("%s\n", screen[i]);
    }
    printf("Player Position: %d\n", playerPos);
}

void spawnAliens() {
    for (int i = 0; i < MAX_ALIENS; i++) {
        if (!aliens[i].alive) {
            aliens[i].x = rand() % WIDTH;
            aliens[i].y = 0;
            aliens[i].alive = 1;
            break; // Spawn one alien at a time
        }
    }
}

void moveAliens() {
    for (int i = 0; i < MAX_ALIENS; i++) {
        if (aliens[i].alive) {
            if (aliens[i].y < HEIGHT - 1) {
                aliens[i].y++;
            } else {
                aliens[i].alive = 0; // Alien goes off screen
            }
        }
    }
}

void drawAliens() {
    for (int i = 0; i < MAX_ALIENS; i++) {
        if (aliens[i].alive) {
            screen[aliens[i].y][aliens[i].x] = '*'; // Draw the alien
        }
    }
}

void clearAliens() {
    for (int i = 0; i < MAX_ALIENS; i++) {
        if (aliens[i].alive) {
            screen[aliens[i].y][aliens[i].x] = ' '; // Clear the alien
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

void handleInput() {
    if (kbhit()) {
        char c = getchar();
        if (c == 'a' && playerPos > 0) {
            playerPos--; // Move left
        } else if (c == 'd' && playerPos < WIDTH - 1) {
            playerPos++; // Move right
        } else if (c == 's') {
            spawnAliens(); // Spawn an alien
        }
    }
}

void updateScreen() {
    clearAliens();
    drawAliens();
    screen[HEIGHT - 1][playerPos] = '^'; // Draw the player
}

int main() {
    setup();
    while (1) {
        handleInput();
        moveAliens();
        updateScreen();
        draw();
        usleep(200000); // Sleep for 200 ms
    }
    return 0;
}