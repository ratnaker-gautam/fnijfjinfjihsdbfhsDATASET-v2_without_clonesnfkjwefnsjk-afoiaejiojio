//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20
#define MAX_ALIENS 5
#define ALIEN_SYMBOL 'A'
#define PLAYER_SYMBOL '^'
#define BULLET_SYMBOL '|'

char screen[HEIGHT][WIDTH + 1];
int player_pos;
int alien_pos[MAX_ALIENS];
int alien_count = 0;
int bullets[HEIGHT][WIDTH] = {0};

void setup() {
    player_pos = WIDTH / 2;
    alien_count = 0;

    // Initialize screen
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            screen[i][j] = ' ';
        }
        screen[i][WIDTH] = '\0';
    }
}

void draw() {
    system("clear");
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            if (bullets[i][j]){
                printf("%c", BULLET_SYMBOL);
            } else {
                printf("%c", screen[i][j]);
            }
        }
        printf("\n");
    }
    printf("Controls: A - left, D - right, SPACE - shoot\n");
}

void place_alien() {
    if (alien_count < MAX_ALIENS) {
        alien_pos[alien_count] = rand() % WIDTH;
        alien_count++;
    }
}

void move_aliens() {
    for (int i = 0; i < alien_count; i++) {
        if (rand() % 2) {
            if (alien_pos[i] > 0)
                alien_pos[i]--;
        } else {
            if (alien_pos[i] < WIDTH - 1)
                alien_pos[i]++;
        }
    }
}

void render_aliens() {
    for (int i = 0; i < alien_count; i++) {
        if (alien_pos[i] < HEIGHT) {
            screen[0][alien_pos[i]] = ALIEN_SYMBOL;
        }
    }
}

void shoot_bullet() {
    for (int j = 0; j < WIDTH; j++) {
        if (bullets[1][j]) {
            bullets[1][j] = 0; // Clear previous bullet
        }
    }
    bullets[1][player_pos] = 1; // Set bullet at player's position
}

void move_bullets() {
    for (int i = HEIGHT - 1; i > 0; i--) {
        if (bullets[i-1][player_pos]) {
            bullets[i][player_pos] = 1;
            bullets[i-1][player_pos] = 0;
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
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

int getkey() {
    if (kbhit()) {
        return getchar();
    }
    return 0;
}

void update() {
    // Clear screen buffer
    memset(screen, ' ', sizeof(screen));
    
    // Move bullets
    move_bullets();

    // Check for bullet collision with aliens
    for (int i = 0; i < alien_count; i++) {
        if (bullets[1][alien_pos[i]]) {
            // Alien hit
            alien_pos[i] = -1; // Remove the alien
            bullets[1][alien_pos[i]] = 0; // Clear bullet
        }
    }

    // Render aliens
    render_aliens();
}

int main() {
    setup();
    place_alien();

    while (1) {
        draw();
        int key = getkey();
        if (key == 'a' && player_pos > 0) {
            player_pos--;
        } else if (key == 'd' && player_pos < WIDTH - 1) {
            player_pos++;
        } else if (key == ' ') {
            shoot_bullet();
        }
        move_aliens();
        update();
        usleep(200000); // Sleep for 200ms
    }

    return 0;
}