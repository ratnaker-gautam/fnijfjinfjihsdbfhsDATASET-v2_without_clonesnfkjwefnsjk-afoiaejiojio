//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 15

char screen[HEIGHT][WIDTH];
int playerPos;
int alienPos[WIDTH];

void initGame();
void draw();
void input();
void update();
int kbhit();
int getch();

int main() {
    initGame();
    
    while (1) {
        draw();
        input();
        update();
        usleep(100000); // Sleep for 100 milliseconds
    }

    return 0;
}

void initGame() {
    system("clear");
    playerPos = WIDTH / 2;
    for (int i = 0; i < WIDTH; i++) {
        alienPos[i] = 1; // Aliens start at the top row
    }
}

void draw() {
    system("clear");

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y == HEIGHT - 1 && x == playerPos) {
                printf("A"); // Player represented by "A"
            } else if (alienPos[x] == y) {
                printf("V"); // Alien represented by "V"
            } else {
                printf(" "); // Empty space
            }
        }
        printf("\n");
    }
}

void input() {
    if (kbhit()) {
        char c = getch();
        if (c == 'a' && playerPos > 0) {
            playerPos--; // Move left
        } else if (c == 'd' && playerPos < WIDTH - 1) {
            playerPos++; // Move right
        } else if (c == 'q') {
            // Quit the game
            exit(0);
        }
    }
}

void update() {
    for (int x = 0; x < WIDTH; x++) {
        if (alienPos[x] < HEIGHT - 1) {
            alienPos[x]++; // Move down
        } else {
            // Reset alien to top
            alienPos[x] = 0;
        }
    }
}

int kbhit() {
    struct termios oldt, newt;
    tcgetattr(fileno(stdin), &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(fileno(stdin), TCSANOW, &newt);
    int oldf = fcntl(fileno(stdin), F_GETFL, 0);
    fcntl(fileno(stdin), F_SETFL, oldf | O_NONBLOCK);

    int ch = getchar();
    
    tcsetattr(fileno(stdin), TCSANOW, &oldt);
    fcntl(fileno(stdin), F_SETFL, oldf);
    
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1; // Key was pressed
    }
    
    return 0; // No key pressed
}

int getch() {
    return getchar();
}