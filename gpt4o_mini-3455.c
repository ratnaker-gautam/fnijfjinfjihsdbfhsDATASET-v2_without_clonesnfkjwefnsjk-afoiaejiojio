//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 15
#define NUM_ORCS 5
#define INITIAL_LIVES 3

char castle[WIDTH];
char orcLine[NUM_ORCS];
int orcPositions[NUM_ORCS];
int knightPosition;
int lives;

int getch(void) {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

void initializeGame() {
    for (int i = 0; i < WIDTH; i++) {
        castle[i] = ' ';
    }
    for (int i = 0; i < NUM_ORCS; i++) {
        orcLine[i] = 'O';
        orcPositions[i] = i * (WIDTH / NUM_ORCS);
    }
    knightPosition = WIDTH / 2;
    lives = INITIAL_LIVES;
}

void draw() {
    system("clear");
    for (int i = 0; i < WIDTH; i++) {
        printf("-");
    }
    printf("\nLives: %d\n", lives);
    
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == HEIGHT - 1 && j == knightPosition) {
                printf("K");
            } else if (i < HEIGHT - 1 && j >= 0 && j < NUM_ORCS && orcLine[j] == 'O') {
                printf("%c", orcLine[j]);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
    for (int i = 0; i < WIDTH; i++) {
        printf("-");
    }
}

void moveOrcs() {
    for (int i = 0; i < NUM_ORCS; i++) {
        if (orcLine[i] == 'O') {
            if (HEIGHT - 1 == lives) {
                orcLine[i] = 'X'; // Orc reaches the castle
            }
        }
    }
}

void checkCollisions() {
    for (int i = 0; i < NUM_ORCS; i++) {
        if (orcLine[i] == 'X' && i == knightPosition) {
            lives--; // Knight lost a life
            orcLine[i] = ' '; // Remove orc
            if (lives <= 0) {
                printf("The castle has fallen! You have perished.\n");
                exit(0);
            }
        }
    }
}

void shoot() {
    for (int i = 0; i < NUM_ORCS; i++) {
        if (orcLine[i] == 'O' && i == knightPosition) {
            orcLine[i] = ' '; // Hit the orc
            break;
        }
    }
}

int main() {
    char input;
    initializeGame();

    while (lives > 0) {
        draw();
        moveOrcs();
        checkCollisions();
        
        input = getch();
        switch (input) {
            case 'a': // move left
                if (knightPosition > 0) knightPosition--;
                break;
            case 'd': // move right
                if (knightPosition < WIDTH - 1) knightPosition++;
                break;
            case ' ': // shoot
                shoot();
                break;
            case 'q': // quit
                printf("You have chosen to flee bravely.\n");
                return 0;
            default:
                break;
        }
        usleep(200000); // Game speed
    }

    return 0;
}