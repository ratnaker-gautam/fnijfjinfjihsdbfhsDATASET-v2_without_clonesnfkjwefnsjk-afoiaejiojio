//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define NUM_DRAGONS 5

char grid[HEIGHT][WIDTH];
int knightPos = WIDTH / 2;
int dragons[NUM_DRAGONS];

void init() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = ' ';
        }
    }
    for (int i = 0; i < NUM_DRAGONS; i++) {
        dragons[i] = rand() % (WIDTH - 1);
    }
}

void draw() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == HEIGHT - 1 && j == knightPos) {
                printf("K");  // Knight
            } else if (i < HEIGHT - 1 && j == dragons[i]) {
                printf("D");  // Dragon
            } else {
                printf("%c", grid[i][j]);
            }
        }
        printf("\n");
    }
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    char ch;
    
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    
    if (read(STDIN_FILENO, &ch, 1) != 1) {
        ch = 0;
    }
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    
    return ch;
}

void moveDragons() {
    for (int i = 0; i < NUM_DRAGONS; i++) {
        if ((rand() % 2) && (dragons[i] < WIDTH - 1)) {
            dragons[i]++;
        } else if (dragons[i] > 0) {
            dragons[i]--;
        }
    }
}

int main() {
    init();
    while (1) {
        draw();
        moveDragons();

        int ch = kbhit();
        if (ch == 'a' && knightPos > 0) {
            knightPos--;
        } else if (ch == 'd' && knightPos < WIDTH - 1) {
            knightPos++;
        } else if (ch == 'q') {
            break;  // Quit
        }

        // Check for a dragon collision
        for (int i = 0; i < NUM_DRAGONS; i++) {
            if (dragons[i] == knightPos) {
                printf("\nA dragon has caught you! Game Over.\n");
                return 0;
            }
        }
        
        usleep(200000);  // Sleep for 0.2 seconds
    }

    return 0;
}