//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <stdbool.h>

#define WIDTH 40
#define HEIGHT 20
#define NUM_ALIENS 5

typedef struct {
    int x, y;
} Entity;

Entity aliens[NUM_ALIENS];
Entity holmes;
int score = 0;

void initializeGame() {
    // Setup Holmes starting position
    holmes.x = WIDTH / 2 - 1;
    holmes.y = HEIGHT - 1;

    // Randomly position the aliens in the game
    for (int i = 0; i < NUM_ALIENS; i++) {
        aliens[i].x = rand() % WIDTH;
        aliens[i].y = i; // Stack them vertically
    }
}

void draw() {
    system("clear"); // Clear the console

    // Draw game area
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y == holmes.y && x == holmes.x) {
                printf("H"); // Holmes
            } else {
                bool isAlien = false;
                for (int i = 0; i < NUM_ALIENS; i++) {
                    if (aliens[i].x == x && aliens[i].y == y) {
                        printf("A"); // Alien
                        isAlien = true;
                        break;
                    }
                }
                if (!isAlien) {
                    printf(" "); // Empty Space
                }
            }
        }
        printf("\n");
    }
    
    printf("Score: %d\n", score);
}

void moveHolmes(int direction) {
    if (direction == 1 && holmes.x < WIDTH - 1) {
        holmes.x += 1; // Move right
    } else if (direction == -1 && holmes.x > 0) {
        holmes.x -= 1; // Move left
    }
}

bool isAlienHit(int alienIndex) {
    if (holmes.y <= aliens[alienIndex].y + 1 && 
        holmes.x == aliens[alienIndex].x) {
        return true;
    }
    return false;
}

void updateGame() {
    for (int i = 0; i < NUM_ALIENS; i++) {
        if (isAlienHit(i)) {
            score += 1; // Increase score for a hit
            // Reset alien position to mimic its death
            aliens[i].x = rand() % WIDTH;
            aliens[i].y = rand() % HEIGHT / 2; // Respawn above the screen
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

int main() {
    srand(time(NULL));
    initializeGame();

    while (true) {
        draw();
        updateGame();
        
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'a') {
                moveHolmes(-1); // Move left
            } else if (ch == 'd') {
                moveHolmes(1); // Move right
            } else if (ch == 'q') {
                break; // Quit the game
            }
        }

        usleep(100000); // Frame delay
    }

    printf("Game Over! Your final score: %d\n", score);
    return 0;
}