//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define NUM_INVADERS 10
#define SHIP 'A'
#define INVADER 'V'
#define BULLET '|'
#define EMPTY ' '

char screen[HEIGHT][WIDTH];
int shipx, shipy;
int invaders[NUM_INVADERS][2];
int bulletx, bullety;
int bullet_active = 0;

void init_game() {
    // Initialize screen with empty spaces
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            screen[y][x] = EMPTY;
        }
    }

    // Set ship position
    shipx = WIDTH / 2;
    shipy = HEIGHT - 1;

    // Create invaders
    for (int i = 0; i < NUM_INVADERS; i++) {
        invaders[i][0] = rand() % (WIDTH - 2) + 1; // random x
        invaders[i][1] = rand() % (HEIGHT / 2);    // random y
    }
}

void draw() {
    // Clear the console
    printf("\033[H\033[J");
    
    // Draw screen
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", screen[y][x]);
        }
        printf("\n");
    }
}

void update_screen() {
    // Clear previous screen
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            screen[y][x] = EMPTY;
        }
    }

    // Draw ship
    screen[shipy][shipx] = SHIP;

    // Draw invaders
    for (int i = 0; i < NUM_INVADERS; i++) {
        screen[invaders[i][1]][invaders[i][0]] = INVADER;
    }

    // Draw bullet
    if (bullet_active) {
        screen[bullety][bulletx] = BULLET;
    }
}

void move_invaders() {
    // Move all invaders down
    for (int i = 0; i < NUM_INVADERS; i++) {
        invaders[i][1]++;
        if (invaders[i][1] >= HEIGHT) {
            invaders[i][1] = 0; // Reset to top if off-screen
            invaders[i][0] = rand() % (WIDTH - 2) + 1; // Random x
        }
    }
}

void fire_bullet() {
    if (!bullet_active) {
        bulletx = shipx;
        bullety = shipy - 1;
        bullet_active = 1;
    }
}

void update_bullet() {
    if (bullet_active) {
        bullety--;
        if (bullety < 0) {
            bullet_active = 0;
        }
    }
}

int kbhit() {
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
        if (c == 'a' && shipx > 0) shipx--;
        if (c == 'd' && shipx < WIDTH - 1) shipx++;
        if (c == ' ') fire_bullet();
    }
}

int main() {
    srand(time(NULL));
    init_game();
  
    while (1) {
        process_input();
        update_bullet();
        move_invaders();
        update_screen();
        draw();
        usleep(100000); // Delay to control game speed
    }

    return 0;
}