//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <stdbool.h>

#define WIDTH 30
#define HEIGHT 20
#define MAX_INVADERS 10

typedef struct {
    int x, y;
} Invader;

typedef struct {
    int x, y;
} Spaceship;

Invader invaders[MAX_INVADERS];
int num_invaders;
Spaceship spaceship;

void setup() {
    spaceship.x = WIDTH / 2;
    spaceship.y = HEIGHT - 1;
    num_invaders = 5;
    for (int i = 0; i < num_invaders; i++) {
        invaders[i].x = i * 5 + 1;
        invaders[i].y = 1;
    }
}

void draw() {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y == spaceship.y && x == spaceship.x) {
                printf("^");
            } else if (y == HEIGHT - 1) {
                printf("-");
            } else {
                bool found = false;
                for (int i = 0; i < num_invaders; i++) {
                    if (y == invaders[i].y && x == invaders[i].x) {
                        printf("V");
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    printf(" ");
                }
            }
        }
        printf("\n");
    }
}

void move_invaders() {
    for (int i = 0; i < num_invaders; i++) {
        invaders[i].y++;
        // If an invader reaches the bottom, reset the game.
        if (invaders[i].y >= HEIGHT) {
            setup(); // reset game if invaders reach the ground
            break;
        }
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
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

char getch() {
    char buf = 0;
    struct termios old = {0};
    if (tcgetattr(0, &old) < 0)
        perror ("tcsetattr()");
    old.c_lflag &= ~(ICANON | ECHO);
    old.c_cc[VMIN] = 1;
    old.c_cc[VTIME] = 0;
    tcsetattr(0, TCSANOW, &old);
    if (read(0, &buf, 1) < 0)
        perror ("read()");
    old.c_lflag |= (ICANON | ECHO);
    tcsetattr(0, TCSANOW, &old);
    return (buf);
}

int main() {
    setup();

    while (true) {
        draw();
        move_invaders();
        if (kbhit()) {
            char ch = getch();
            if (ch == 'a' && spaceship.x > 0) {
                spaceship.x--;
            } else if (ch == 'd' && spaceship.x < WIDTH - 1) {
                spaceship.x++;
            } else if (ch == 'q') {
                break; // exit game
            }
        }
        usleep(100000); // Create a delay
    }

    printf("Game Over\n");
    return 0;
}