//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20
#define INVADERS 5
#define BULLET_MAX 5

typedef struct {
    int x, y;
} Position;

Position juliet;
Position invaders[INVADERS];
Position bullets[BULLET_MAX];
int bullet_count = 0;
int score = 0;
int game_over = 0;

void setup() {
    juliet.x = WIDTH / 2;
    juliet.y = HEIGHT - 1;

    for(int i = 0; i < INVADERS; i++) {
        invaders[i].x = i * (WIDTH / INVADERS);
        invaders[i].y = 0;
    }
}

void draw() {
    system("clear");
    for (int i = 0; i < WIDTH + 2; i++)
        printf("#");
    printf("\n");

    for (int y = 0; y < HEIGHT; y++) {
        printf("#");
        for (int x = 0; x < WIDTH; x++) {
            if (x == juliet.x && y == juliet.y)
                printf("J");  // Juliet's position
            else if (y == invaders[0].y && x == invaders[0].x)
                printf("R");  // Romeo's friends
            else if (bullets[0].y == y && bullets[0].x == x)
                printf("|");  // Bullet
            else
                printf(" ");
        }
        printf("#\n");
    }

    for (int i = 0; i < WIDTH + 2; i++)
        printf("#");
    printf("\nScore: %d\n", score);
}

void fire_bullet() {
    if (bullet_count < BULLET_MAX) {
        bullets[bullet_count].x = juliet.x;
        bullets[bullet_count].y = juliet.y - 1;
        bullet_count++;
    }
}

void move_invaders() {
    for (int i = 0; i < INVADERS; i++) {
        invaders[i].y++;
        if (invaders[i].y >= HEIGHT) {
            game_over = 1;  // Game over if invader reaches the bottom
        }
    }
}

void move_bullets() {
    for (int i = 0; i < bullet_count; i++) {
        bullets[i].y--;
        if (bullets[i].y < 0) {
            bullets[i] = bullets[bullet_count - 1];
            bullet_count--;
        }
    }
}

void check_collision() {
    for (int i = 0; i < bullet_count; i++) {
        for (int j = 0; j < INVADERS; j++) {
            if (bullets[i].x == invaders[j].x && bullets[i].y == invaders[j].y) {
                score++;
                bullets[i] = bullets[bullet_count - 1];
                bullet_count--;
                // Reset the invader position for simplicity, you can improve opponents here
                invaders[j].y = -1; 
                invaders[j].x = -1; 
            }
        }
    }
}

char getch() {
    struct termios oldt, newt;
    char ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

int main() {
    setup();
    while (!game_over) {
        draw();
        char c = getch();
        if (c == 'a' && juliet.x > 0) {
            juliet.x--;  // Move left
        } else if (c == 'd' && juliet.x < WIDTH - 1) {
            juliet.x++;  // Move right
        } else if (c == ' ') {
            fire_bullet();  // Fire bullet
        }
        
        move_invaders();
        move_bullets();
        check_collision();
        
        usleep(100000);  // Control the game speed
    }
    printf("Game Over! Your score was: %d\n", score);
    return 0;
}